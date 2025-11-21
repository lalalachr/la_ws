#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os, cv2, numpy as np, threading
import rospy
from std_msgs.msg import String, Int16MultiArray
from keyhole_detector.msg import ControllerState
from ultralytics import YOLO
import warnings, logging

warnings.filterwarnings("ignore")
logging.getLogger("ultralytics").setLevel(logging.ERROR)


# ============================================================
# ★★★★★ FastRTSP - 最终版（GStreamer，不偏色，超低延迟） ★★★★★
# ============================================================
class FastRTSP:
    def __init__(self, rtsp_url):
        # GStreamer pipeline （关键：不偏色、丢旧帧）
        pipeline = (
            f"rtspsrc location={rtsp_url} latency=0 ! "
            "rtph264depay ! h264parse ! avdec_h264 ! "
            "videoconvert ! video/x-raw,format=BGR ! "
            "appsink drop=true sync=false"
        )

        self.cap = cv2.VideoCapture(pipeline, cv2.CAP_GSTREAMER)

        if not self.cap.isOpened():
            print(f"[FastRTSP] ERROR: 无法打开 {rtsp_url}")

        self.latest_frame = None
        self.running = True
        self.thread = threading.Thread(target=self._update, daemon=True)
        self.thread.start()

    def _update(self):
        while self.running:
            ret, frame = self.cap.read()
            if ret:
                self.latest_frame = frame

    def read(self):
        return self.latest_frame

    def release(self):
        self.running = False
        try:
            self.cap.release()
        except:
            pass


# ============================================================
#  自动控制主类（核心逻辑保持你的原始版本）
# ============================================================
class AutoSpreaderController:

    def __init__(self):
        rospy.init_node("auto_spreader_controller")

        # ============== 参数 ==============
        self.down_mode = rospy.get_param("~down_mode", "camera")
        self.up_mode   = rospy.get_param("~up_mode",   "camera")

        self.down_camera_url = rospy.get_param("~down_camera_url", "")
        self.up_camera_url   = rospy.get_param("~up_camera_url",   "")

        self.down_video_path = rospy.get_param("~down_video_path", "")
        self.up_video_path   = rospy.get_param("~up_video_path",   "")

        self.down_model_path = rospy.get_param("~down_model_path", "")
        self.up_model_path   = rospy.get_param("~up_model_path", "")

        self.show_result = rospy.get_param("~show_result", True)
        self.display_scale = rospy.get_param("~display_scale", 0.5)

        # 偏移
        self.dx_offset = rospy.get_param("~dx_offset", -20.0)
        self.dy_offset = rospy.get_param("~dy_offset", -200.0)
        self.dx_window = rospy.get_param("~dx_window", 20.0)
        self.dy_window = rospy.get_param("~dy_window", 20.0)
        self.stable_frames_needed = rospy.get_param("~stable_frames_needed", 5)

        # 模板匹配
        self.use_template  = rospy.get_param("~use_template", True)
        self.template_path = rospy.get_param("~template_path", "")
        self.tm_threshold  = rospy.get_param("~tm_threshold", 0.65)
        self.roi_x = rospy.get_param("~roi_x", 0)
        self.roi_y = rospy.get_param("~roi_y", 0)
        self.roi_w = rospy.get_param("~roi_w", 0)
        self.roi_h = rospy.get_param("~roi_h", 0)

        # 状态机
        self.state = "OFF"
        self.running = False
        self.info = "waiting"
        self.stable_h = 0
        self.stable_v = 0

        # ROS
        self.sub_cmd = rospy.Subscriber("/auto_ctrl_cmd", String, self.cmd_callback)
        self.pub_state = rospy.Publisher("/controller_state", ControllerState, queue_size=1)
        self.pub_id2 = rospy.Publisher("/forklift/cmd/id2", Int16MultiArray, queue_size=1)
        self.pub_id3 = rospy.Publisher("/forklift/cmd/id3", Int16MultiArray, queue_size=1)

        # YOLO
        self.down_model = YOLO(self.down_model_path)
        self.up_model   = YOLO(self.up_model_path)

        # 模板
        self.template = None
        if self.use_template and os.path.exists(self.template_path):
            self.template = cv2.imread(self.template_path, cv2.IMREAD_GRAYSCALE)
            self.tH, self.tW = self.template.shape[:2]
            print("[AutoCtrl] 模板加载成功")

        # 相机
        self.cap_down = None
        self.cap_up = None

        print("[AutoCtrl] 初始化完成。等待 start 指令。")

    # ============================================================
    def cmd_callback(self, msg):
        cmd = msg.data.strip().lower()

        if cmd == "start":
            print("[AutoCtrl] START")
            self.open_sources()
            self.running = True
            self.state = "HORIZ"
            self._stop_all()

        elif cmd == "reset":
            print("[AutoCtrl] RESET")
            self.running = False
            self.state = "OFF"
            self._stop_all()
            self.close_sources()

        self.publish_state()

    # ============================================================
    # 相机源
    # ============================================================
    def open_sources(self):

        # 下视
        if self.down_mode == "camera":
            self.cap_down = FastRTSP(self.down_camera_url)
        else:
            self.cap_down = cv2.VideoCapture(self.down_video_path)

        # 上视
        if self.up_mode == "camera":
            self.cap_up = FastRTSP(self.up_camera_url)
        else:
            self.cap_up = cv2.VideoCapture(self.up_video_path)

    def close_sources(self):
        if self.cap_down:
            self.cap_down.release()
        if self.cap_up:
            self.cap_up.release()
        cv2.destroyAllWindows()

    # fast read wrapper
    def read_frame(self, cap):
        if isinstance(cap, FastRTSP):
            return cap.read()
        else:
            ok, frame = cap.read()
            return frame if ok else None

    # ============================================================
    # 主循环
    # ============================================================
    def spin(self):
        rate = rospy.Rate(30)
        while not rospy.is_shutdown():

            if not self.running:
                self.show_idle()
                rate.sleep()
                continue

            if self.state == "HORIZ":
                self.process_horiz()

            elif self.state == "VERT":
                self.process_vert()

            rate.sleep()

    # ============================================================
    # 水平控制（完全保留你的旧逻辑）
    # ============================================================
    def process_horiz(self):

        frame = self.read_frame(self.cap_down)
        if frame is None:
            self.info = "下视无帧"
            return

        draw = frame.copy()

        # YOLO 检测 keyhole
        res = self.down_model(frame)
        keyhole_box = None
        for b in res[0].boxes:
            if res[0].names[int(b.cls)].lower() == "keyhole":
                keyhole_box = list(map(int, b.xyxy[0]))
                break

        # 模板匹配锁脚
        lockfoot_box = None
        if self.template is not None:
            x,y,w,h = self.roi_x,self.roi_y,self.roi_w,self.roi_h
            roi = cv2.cvtColor(frame[y:y+h, x:x+w], cv2.COLOR_BGR2GRAY)
            mt = cv2.matchTemplate(roi, self.template, cv2.TM_CCOEFF_NORMED)
            _, maxVal, _, maxLoc = cv2.minMaxLoc(mt)
            if maxVal >= self.tm_threshold:
                sx,sy = maxLoc
                lx,ly = x+sx, y+sy
                lockfoot_box = [lx, ly, lx+self.tW, ly+self.tH]
                cv2.rectangle(draw,(lx,ly),(lx+self.tW,ly+self.tH),(255,0,0),2)

        # 没检测到
        if keyhole_box is None or lockfoot_box is None:
            self.info = "HORIZ 没检测到目标"
            self._horiz_cmd(0)
            self.show_draw(draw,"Down - HORIZ")
            return

        # 计算 dx
        khx = (keyhole_box[0]+keyhole_box[2])/2
        lfx = (lockfoot_box[0]+lockfoot_box[2])/2

        dx_raw = lfx-khx
        dx_corr = dx_raw - self.dx_offset

        # 控制
        if abs(dx_corr)<=self.dx_window:
            self.stable_h += 1
            cmd = 0
        else:
            self.stable_h = 0
            cmd = 1 if dx_corr>0 else -1

        done = self.stable_h>=self.stable_frames_needed
        if done:
            cmd = 0

        self._horiz_cmd(cmd)

        # 可视化
        cv2.line(draw,(int(khx),200),(int(lfx),600),(0,255,255),2)
        cv2.putText(draw,f"dx_raw={dx_raw:.1f} dx_corr={dx_corr:.1f}",
                    (50,50),cv2.FONT_HERSHEY_SIMPLEX,0.7,(0,255,255),2)
        if done:
            cv2.putText(draw,"HORIZ DONE",(50,120),cv2.FONT_HERSHEY_SIMPLEX,1.2,(0,255,0),3)

        self.show_draw(draw,"Down - HORIZ")

        if done:
            print("[AutoCtrl] 水平完成 → 进入垂直控制")
            self.state="VERT"
            self.stable_h=0
            self._stop_all()

        self.publish_state()

    # ============================================================
    # 垂直控制（同样保留你的旧逻辑）
    # ============================================================
    def process_vert(self):

        frame = self.read_frame(self.cap_up)
        if frame is None:
            self.info="上视无帧"
            return

        draw = frame.copy()

        res = self.up_model(frame)
        keyhole_box = None
        lock_box = None

        for b in res[0].boxes:
            name = res[0].names[int(b.cls)].lower()
            if name=="keyhole":
                keyhole_box = list(map(int,b.xyxy[0]))
            elif name=="key":
                lock_box = list(map(int,b.xyxy[0]))

        if keyhole_box is None or lock_box is None:
            self.info="VERT 未检测到目标"
            self._vert_cmd(0)
            self.show_draw(draw,"Up - VERT")
            return

        khy=(keyhole_box[1]+keyhole_box[3])/2
        lky=(lock_box[1]+lock_box[3])/2

        dy_raw = lky-khy
        dy_corr= dy_raw - self.dy_offset

        if abs(dy_corr)<=self.dy_window:
            self.stable_v+=1
            cmd=0
        else:
            self.stable_v=0
            cmd = 1 if dy_corr>0 else -1

        done = self.stable_v>=self.stable_frames_needed
        if done:
            cmd=0

        self._vert_cmd(cmd)

        cv2.line(draw,(600,int(khy)),(600,int(lky)),(0,255,255),3)
        cv2.putText(draw,f"dy_raw={dy_raw:.1f} dy_corr={dy_corr:.1f}",
                    (50,50),cv2.FONT_HERSHEY_SIMPLEX,0.7,(0,255,255),2)

        if done:
            cv2.putText(draw,"VERT DONE",(50,120),cv2.FONT_HERSHEY_SIMPLEX,1.3,(0,255,0),3)

        self.show_draw(draw,"Up - VERT")

        if done:
            print("[AutoCtrl] 垂直完成 → DONE")
            self.state="DONE"
            self._stop_all()

        self.publish_state()

    # ============================================================
    # 显示
    # ============================================================
    def show_draw(self,frame,name):
        if not self.show_result:
            return
        f=cv2.resize(frame,None,fx=self.display_scale,fy=self.display_scale)
        cv2.imshow(name,f)
        cv2.waitKey(1)

    def show_idle(self):
        if not self.show_result:
            return
        img=np.zeros((200,600,3),dtype=np.uint8)
        cv2.putText(img,f"STATE:{self.state}",(20,80),
            cv2.FONT_HERSHEY_SIMPLEX,0.9,(0,255,0),2)
        cv2.putText(img,self.info,(20,150),
            cv2.FONT_HERSHEY_SIMPLEX,0.7,(0,255,255),2)
        img=cv2.resize(img,None,fx=self.display_scale,fy=self.display_scale)
        cv2.imshow("Auto Controller",img)
        cv2.waitKey(1)

    # ============================================================
    # 控制输出（保持你的原始编码）
    # ============================================================
    def _horiz_cmd(self,cmd):
        msg=Int16MultiArray()
        if cmd==-1: msg.data=[0,0,0,0,0x90,0,0,0]
        elif cmd==1:msg.data=[0,0,0,0,0x88,0,0,0]
        else:       msg.data=[0,0,0,0,0x80,0,0,0]
        #self.pub_id3.publish(msg)

    def _vert_cmd(self,cmd):
        msg=Int16MultiArray()
        if cmd==1: msg.data=[500,0,0,0]
        elif cmd==-1: msg.data=[0,500,0,0]
        else: msg.data=[0,0,0,0]
        #self.pub_id2.publish(msg)

    def _stop_all(self):
        #self.pub_id3.publish(Int16MultiArray(data=[0,0,0,0,0x80,0,0,0]))
        #self.pub_id2.publish(Int16MultiArray(data=[0,0,0,0]))
        None

    def publish_state(self):
        st=ControllerState()
        st.state=self.state
        st.info=self.info
        self.pub_state.publish(st)


# ============================================================
if __name__=="__main__":
    try:
        node=AutoSpreaderController()
        node.spin()
    except rospy.ROSInterruptException:
        pass
