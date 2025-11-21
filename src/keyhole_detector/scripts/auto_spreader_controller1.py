#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import os, cv2, numpy as np
import rospy
from std_msgs.msg import String, Int16MultiArray
from keyhole_detector.msg import ControllerState  # 若无此msg，可注释相关发布行
from ultralytics import YOLO
import warnings, logging
warnings.filterwarnings("ignore")
logging.getLogger("ultralytics").setLevel(logging.ERROR)


class AutoSpreaderController:
    def __init__(self):
        rospy.init_node("auto_spreader_controller", anonymous=True)

        # ============== 源与模型 ==============
        self.down_mode       = rospy.get_param("~down_mode", "video")     # "camera" / "video"
        self.down_camera_url = rospy.get_param("~down_camera_url", "")
        self.down_video_path = rospy.get_param("~down_video_path", "")
        self.down_model_path = rospy.get_param("~down_model_path", "")

        self.up_mode         = rospy.get_param("~up_mode", "video")       # "camera" / "video"
        self.up_camera_url   = rospy.get_param("~up_camera_url", "")
        self.up_video_path   = rospy.get_param("~up_video_path", "")
        self.up_model_path   = rospy.get_param("~up_model_path", "")

        # ============== 显示与尺寸 ==============
        self.show_result   = rospy.get_param("~show_result", True)
        self.display_scale = float(rospy.get_param("~display_scale", 0.5))
        self.display_width = int(rospy.get_param("~display_width", 0))    # 0表示按scale缩放
        self.display_height= int(rospy.get_param("~display_height", 0))

        # ============== 偏移/阈值/防抖 ==============
        self.dx_offset = float(rospy.get_param("~dx_offset", -20.0))   # 水平成零校正（像素）
        self.dy_offset = float(rospy.get_param("~dy_offset", -200.0))  # 垂直零校正（像素）
        self.dx_window = float(rospy.get_param("~dx_window", 20.0))    # 水平完成窗口
        self.dy_window = float(rospy.get_param("~dy_window", 20.0))    # 垂直完成窗口
        self.stable_frames_needed = int(rospy.get_param("~stable_frames_needed", 5))

        # ============== 模板匹配（锁脚） ==============
        self.use_template  = rospy.get_param("~use_template", True)
        self.template_path = rospy.get_param("~template_path", "")
        self.tm_threshold  = float(rospy.get_param("~tm_threshold", 0.65))
        self.roi_x = int(rospy.get_param("~roi_x", 0))
        self.roi_y = int(rospy.get_param("~roi_y", 0))
        self.roi_w = int(rospy.get_param("~roi_w", 0))
        self.roi_h = int(rospy.get_param("~roi_h", 0))

        # ============== 状态机 ==============
        self.state = "OFF"  # OFF / HORIZ / VERT / DONE
        self.info = "waiting"
        self.running = False
        self.stable_count_horiz = 0
        self.stable_count_vert  = 0

        # ============== ROS I/O ==============
        self.cmd_sub   = rospy.Subscriber("/auto_ctrl_cmd", String, self.cmd_callback)
        self.state_pub = rospy.Publisher("/controller_state", ControllerState, queue_size=1)
        self.pub_id2   = rospy.Publisher("/forklift/cmd/id2", Int16MultiArray, queue_size=1)  # 垂直
        self.pub_id3   = rospy.Publisher("/forklift/cmd/id3", Int16MultiArray, queue_size=1)  # 水平

        # ============== 模型与模板 ==============
        if not os.path.exists(self.down_model_path):
            rospy.logwarn(f"[AutoCtrl] 下视模型不存在: {self.down_model_path}")
        if not os.path.exists(self.up_model_path):
            rospy.logwarn(f"[AutoCtrl] 上视模型不存在: {self.up_model_path}")
        self.down_model = YOLO(self.down_model_path) if self.down_model_path else None
        self.up_model   = YOLO(self.up_model_path)   if self.up_model_path   else None

        self.template = None
        if self.use_template and os.path.exists(self.template_path):
            self.template = cv2.imread(self.template_path, cv2.IMREAD_GRAYSCALE)
            if self.template is None:
                rospy.logwarn(f"[AutoCtrl] 模板加载失败: {self.template_path}")
            else:
                self.tH, self.tW = self.template.shape[:2]
                rospy.loginfo(f"[AutoCtrl] 模板加载成功 size=({self.tW}x{self.tH})")

        # ============== 打开源（延后到start时） ==============
        self.cap_down = None
        self.cap_up   = None
        rospy.loginfo("[AutoCtrl] 初始化完成，等待 start/reset 指令。")

    # ----------------- 命令回调 -----------------
    def cmd_callback(self, msg):
        cmd = msg.data.strip().lower()
        if cmd == "start":
            rospy.loginfo("[AutoCtrl] START -> 重新打开上下视源")
            self.open_sources()
            self.running = True
            self.state = "HORIZ"
            self.info  = "水平控制中"
            self._publish_stop_all()  # 启动先发停止，避免残留动作
        elif cmd == "reset":
            rospy.loginfo("[AutoCtrl] RESET -> 关闭源并复位")
            self.running = False
            self.state = "OFF"
            self.info  = "waiting"
            self._publish_stop_all()
            self.close_sources()
        elif cmd == "stop":
            rospy.loginfo("[AutoCtrl] STOP -> 停止控制但不复位视频")
            self.running = False
            self.state = "OFF"
            self.info  = "stopped"
            self._publish_stop_all()
        self._publish_state()

    # ----------------- 源控制 -----------------
    def open_sources(self):
        if self.cap_down: self.cap_down.release()
        if self.cap_up:   self.cap_up.release()
        self.cap_down = self._open_one_source(self.down_mode, self.down_camera_url, self.down_video_path, "down")
        self.cap_up   = self._open_one_source(self.up_mode, self.up_camera_url,   self.up_video_path,   "up")

    def close_sources(self):
        if self.cap_down: self.cap_down.release(); self.cap_down = None
        if self.cap_up:   self.cap_up.release();   self.cap_up   = None
        cv2.destroyAllWindows()

    def _open_one_source(self, mode, url, path, name):
        src = url if mode == "camera" else path
        cap = cv2.VideoCapture(src)
        if not cap.isOpened():
            rospy.logwarn(f"[AutoCtrl] 无法打开{name}源: {src}")
        else:
            rospy.loginfo(f"[AutoCtrl] 打开{name}源: {src}")
        return cap

    # ----------------- 主循环 -----------------
    def spin(self):
        rate = rospy.Rate(20)
        while not rospy.is_shutdown():
            if not self.running:
                self._show_idle()
                rate.sleep()
                continue

            if self.state == "HORIZ":
                self._process_horiz()
            elif self.state == "VERT":
                self._process_vert()
            elif self.state == "DONE":
                self._show_idle()

            rate.sleep()

    # ----------------- 水平控制（下视） -----------------
    def _process_horiz(self):
        frame = self._read_frame(self.cap_down)
        if frame is None:
            self.info = "下视无帧/结束"
            self._publish_state()
            return

        draw = frame.copy()
        keyhole_box = None
        lockfoot_box = None

        # YOLO 检锁孔
        if self.down_model is not None:
            res = self.down_model(frame)
            boxes = res[0].boxes
            names = res[0].names
            if boxes is not None:
                for b in boxes:
                    if names[int(b.cls)].lower() == "keyhole":
                        keyhole_box = list(map(int, b.xyxy[0]))
                        break

        # 模板匹配锁脚（带 ROI）
        if self.template is not None:
            rx, ry, rw, rh = self._sanitize_roi(frame.shape[1], frame.shape[0], self.roi_x, self.roi_y, self.roi_w, self.roi_h)
            gray_roi = cv2.cvtColor(frame[ry:ry+rh, rx:rx+rw], cv2.COLOR_BGR2GRAY)
            mt = cv2.matchTemplate(gray_roi, self.template, cv2.TM_CCOEFF_NORMED)
            _, maxVal, _, maxLoc = cv2.minMaxLoc(mt)
            if maxVal >= self.tm_threshold:
                sx, sy = maxLoc
                x1, y1 = rx + sx, ry + sy
                x2, y2 = x1 + self.tW, y1 + self.tH
                lockfoot_box = [x1, y1, x2, y2]
                # 画模板框
                cv2.rectangle(draw, (x1, y1), (x2, y2), (255, 0, 0), 2)

        horiz_cmd = 0
        completed = False
        dx_raw = dx_corr = 0.0

        if keyhole_box and lockfoot_box:
            khx = (keyhole_box[0] + keyhole_box[2]) / 2.0
            khy = (keyhole_box[1] + keyhole_box[3]) / 2.0
            lfx = (lockfoot_box[0] + lockfoot_box[2]) / 2.0
            lfy = (lockfoot_box[1] + lockfoot_box[3]) / 2.0

            dx_raw  = lfx - khx
            dx_corr = dx_raw - self.dx_offset

            # 控制判断（含防抖）
            if -self.dx_window <= dx_corr <= self.dx_window:
                self.stable_count_horiz += 1
                horiz_cmd = 0
            else:
                self.stable_count_horiz = 0
                horiz_cmd = 1 if dx_corr > 0 else -1  # 右正左负 → 右移/左移

            if self.stable_count_horiz >= self.stable_frames_needed:
                horiz_cmd = 0
                completed = True

            # 发布 CAN 命令
            self._publish_horiz_cmd(horiz_cmd)

            # 画框、点、连线与文字
            cv2.rectangle(draw, (keyhole_box[0], keyhole_box[1]), (keyhole_box[2], keyhole_box[3]), (0,255,0), 2)
            cv2.circle(draw, (int(khx), int(khy)), 5, (0,255,0), -1)
            cv2.circle(draw, (int(lfx), int(lfy)), 5, (255,0,0), -1)
            cv2.line(draw, (int(khx), int(khy)), (int(lfx), int(lfy)), (0,255,255), 2)

            midx, midy = int((khx + lfx)/2), int((khy + lfy)/2)
            cv2.putText(draw, f"dx_raw={dx_raw:.1f} dx_corr={dx_corr:.1f}", (midx - 110, midy - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.65, (0,255,255), 2)

            if completed:
                cv2.putText(draw, "Move Done", (50, 60), cv2.FONT_HERSHEY_SIMPLEX, 1.2, (0,255,0), 3)

            self.info = f"HORIZ raw={dx_raw:.1f} corr={dx_corr:.1f} cnt={self.stable_count_horiz}"
        else:
            self.info = "HORIZ 未检测到锁孔或锁脚"
            self._publish_horiz_cmd(0)  # 安全：无检测时停止

        # 显示
        if self.show_result:
            disp = self._resize_display(draw)
            cv2.imshow("Down - HORIZ", disp)
            cv2.waitKey(1)

        if completed:
            rospy.loginfo("[AutoCtrl] ✅ 平移完成 -> 转入垂直控制")
            self.state = "VERT"
            self.stable_count_horiz = 0
            self._publish_stop_all()

        self._publish_state()

    # ----------------- 垂直控制（上视） -----------------
    def _process_vert(self):
        frame = self._read_frame(self.cap_up)
        if frame is None:
            self.info = "上视无帧/结束"
            self._publish_state()
            return

        draw = frame.copy()
        keyhole_box = None
        lock_box = None

        # YOLO 检锁孔与锁
        if self.up_model is not None:
            res = self.up_model(frame)
            boxes = res[0].boxes
            names = res[0].names
            if boxes is not None:
                for b in boxes:
                    label = names[int(b.cls)].lower()
                    if label == "keyhole":
                        keyhole_box = list(map(int, b.xyxy[0]))
                    elif label == "key":
                        lock_box = list(map(int, b.xyxy[0]))

        vert_cmd = 0
        completed = False
        dy_raw = dy_corr = 0.0

        if keyhole_box and lock_box:
            khx = (keyhole_box[0] + keyhole_box[2]) / 2.0
            khy = (keyhole_box[1] + keyhole_box[3]) / 2.0
            lkx = (lock_box[0] + lock_box[2]) / 2.0
            lky = (lock_box[1] + lock_box[3]) / 2.0

            dy_raw  = lky - khy
            dy_corr = dy_raw - self.dy_offset

            # 控制判断（含防抖）
            if -self.dy_window <= dy_corr <= self.dy_window:
                self.stable_count_vert += 1
                vert_cmd = 0
            else:
                self.stable_count_vert = 0
                vert_cmd = 1 if dy_corr > 0 else -1  # 下为正 → 上升/下降

            if self.stable_count_vert >= self.stable_frames_needed:
                vert_cmd = 0
                completed = True

            # 发布 CAN 命令
            self._publish_vert_cmd(vert_cmd)

            # 画框、连线与文字
            cv2.rectangle(draw, (keyhole_box[0], keyhole_box[1]), (keyhole_box[2], keyhole_box[3]), (0,255,0), 2)
            cv2.rectangle(draw, (lock_box[0], lock_box[1]), (lock_box[2], lock_box[3]), (255,0,0), 2)
            cv2.line(draw, (int(khx), int(khy)), (int(lkx), int(lky)), (0,255,255), 2)

            midx, midy = int((khx + lkx)/2), int((khy + lky)/2)
            cv2.putText(draw, f"dy_raw={dy_raw:.1f} dy_corr={dy_corr:.1f}", (midx - 110, midy - 10),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.65, (0,255,255), 2)

            if completed:
                cv2.putText(draw, "Lift Done", (50, 60), cv2.FONT_HERSHEY_SIMPLEX, 1.2, (0,255,0), 3)

            self.info = f"VERT raw={dy_raw:.1f} corr={dy_corr:.1f} cnt={self.stable_count_vert}"
        else:
            self.info = "VERT 未检测到锁或锁孔"
            self._publish_vert_cmd(0)  # 安全：无检测时停止

        # 显示
        if self.show_result:
            disp = self._resize_display(draw)
            cv2.imshow("Up - VERT", disp)
            cv2.waitKey(1)

        if completed:
            rospy.loginfo("[AutoCtrl] ✅ 垂直完成 -> 一次抓放完成")
            self.state = "DONE"
            self.stable_count_vert = 0
            self._publish_stop_all()

        self._publish_state()

    # ----------------- 发布 CAN 命令 -----------------
    def _publish_horiz_cmd(self, direction):
        """
        水平控制 -> /forklift/cmd/id3 (Int16MultiArray)
        左移：...0x88..., 右移：...0x90..., 停止：全零(8字节)
        """
        msg = Int16MultiArray()
        if direction == -1:   # 左移
            msg.data = [0x00, 0x00, 0x00, 0x00, 0x90, 0x00, 0x00, 0x00]
        elif direction == 1:  # 右移
            msg.data = [0x00, 0x00, 0x00, 0x00, 0x88, 0x00, 0x00, 0x00]
        else:                 # 停止
            msg.data = [0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00]
        # self.pub_id3.publish(msg)

    def _publish_vert_cmd(self, direction):
        """
        垂直控制 -> /forklift/cmd/id2 (Int16MultiArray)
        上升：[500,0,0,0]；下降：[0,500,0,0]；停止：[0,0,0,0]
        """
        msg = Int16MultiArray()
        if direction == 1:     # 上升
            msg.data = [500, 0, 0, 0]
        elif direction == -1:  # 下降
            msg.data = [0, 500, 0, 0]
        else:                  # 停止
            msg.data = [0, 0, 0, 0]
        #self.pub_id2.publish(msg)

    def _publish_stop_all(self):
        msg3 = Int16MultiArray(); msg3.data = [0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00]
        msg2 = Int16MultiArray(); msg2.data = [0, 0, 0, 0]
        # self.pub_id3.publish(msg3)
        # self.pub_id2.publish(msg2)

    # ----------------- 工具与显示 -----------------
    def _read_frame(self, cap):
        if cap is None:
            return None
        ok, frame = cap.read()
        if not ok:
            return None
        return frame

    def _resize_display(self, frame):
        if self.display_width > 0 and self.display_height > 0:
            return cv2.resize(frame, (self.display_width, self.display_height))
        if self.display_scale != 1.0:
            return cv2.resize(frame, None, fx=self.display_scale, fy=self.display_scale)
        return frame

    def _show_idle(self):
        if not self.show_result:
            return
        canvas = np.zeros((200, 480, 3), dtype=np.uint8)
        cv2.putText(canvas, f"STATE: {self.state}", (10, 70), cv2.FONT_HERSHEY_SIMPLEX, 0.9, (0,255,0), 2)
        cv2.putText(canvas, self.info,           (10, 130), cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0,255,255), 2)
        canvas = self._resize_display(canvas)
        cv2.imshow("Auto Controller", canvas)
        cv2.waitKey(1)

    def _publish_state(self):
        try:
            st = ControllerState()
            st.state = self.state
            st.info  = self.info
            self.state_pub.publish(st)
        except Exception:
            pass  # 若无自定义msg，忽略

    def _sanitize_roi(self, W, H, x, y, w, h):
        if w <= 0 or h <= 0:
            return 0, 0, W, H
        x = max(0, min(W - 1, x))
        y = max(0, min(H - 1, y))
        w = max(1, min(W - x, w))
        h = max(1, min(H - y, h))
        return x, y, w, h


if __name__ == "__main__":
    try:
        node = AutoSpreaderController()
        node.spin()
    except rospy.ROSInterruptException:
        pass
