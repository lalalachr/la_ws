#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
from ultralytics import YOLO
from std_msgs.msg import String
from keyhole_detector.msg import KeyholeResult, KeyholePairResult
import cv2
import os
import numpy as np
import time

class KeyholeDetectorNode:
    def __init__(self):
        rospy.init_node('keyhole_detector_node', anonymous=True)

        # --- 公共参数 ---
        self.model_path  = rospy.get_param("~model_path", "/home/lala/la_ws/src/keyhole_detector/model/best.pt")
        self.mode        = rospy.get_param("~mode", "image")  # camera / video / image
        self.camera_url  = rospy.get_param("~camera_url", "")
        self.video_path  = rospy.get_param("~video_path", "")
        self.image_path  = rospy.get_param("~image_path", "")
        self.show_result = rospy.get_param("~show_result", True)

        # --- 显示窗口控制 ---
        self.display_scale  = float(rospy.get_param("~display_scale", 0.5))
        self.display_width  = int(rospy.get_param("~display_width", 0))
        self.display_height = int(rospy.get_param("~display_height", 0))

        # --- 锁脚模板匹配参数 ---
        self.use_template = rospy.get_param("~use_template", True)
        self.template_path = rospy.get_param("~template_path", "/home/lala/la_ws/src/keyhole_detector/model/lockfoot_template.png")
        self.tm_threshold  = float(rospy.get_param("~tm_threshold", 0.6))  # 匹配阈值
        self.roi_x = int(rospy.get_param("~roi_x", 0))
        self.roi_y = int(rospy.get_param("~roi_y", 0))
        self.roi_w = int(rospy.get_param("~roi_w", 0))
        self.roi_h = int(rospy.get_param("~roi_h", 0))

        # --- 加载模型 ---
        rospy.loginfo(f"[KeyholeDetector] Loading model: {self.model_path}")
        self.model = YOLO(self.model_path)

        # --- 加载模板 ---
        self.template = None
        self.tH = self.tW = 0
        if self.use_template and os.path.exists(self.template_path):
            self.template = cv2.imread(self.template_path, cv2.IMREAD_GRAYSCALE)
            if self.template is not None:
                self.tH, self.tW = self.template.shape[:2]
                rospy.loginfo(f"[KeyholeDetector] Template loaded: {self.template_path} size=({self.tW}x{self.tH})")
            else:
                rospy.logwarn(f"[KeyholeDetector] Cannot read template image: {self.template_path}")
        elif self.use_template:
            rospy.logwarn(f"[KeyholeDetector] Template not found: {self.template_path}")

        # --- ROS接口 ---
        self.result_pub  = rospy.Publisher('/keyhole_result', KeyholeResult, queue_size=1)
        self.pair_pub    = rospy.Publisher('/keyhole_pair_result', KeyholePairResult, queue_size=1)
        self.cmd_sub     = rospy.Subscriber('/keyhole_detect_cmd', String, self.cmd_callback)

        rospy.loginfo(f"[KeyholeDetector] Node started, mode={self.mode}, show_result={self.show_result}")

    # --------- 指令入口 ----------
    def cmd_callback(self, msg):
        if msg.data.strip().lower() != "start":
            rospy.logwarn(f"Unknown command: {msg.data}")
            return
        if self.mode == "image":
            self.detect_image(self.image_path)
        elif self.mode in ["video", "camera"]:
            source = self.video_path if self.mode == "video" else self.camera_url
            self.detect_video(source)
        else:
            rospy.logerr(f"Unsupported mode: {self.mode}")

    # --------- 图片检测 ----------
    def detect_image(self, path):
        if not os.path.exists(path):
            rospy.logerr(f"Image not found: {path}")
            return
        frame = cv2.imread(path)
        if frame is None:
            rospy.logerr(f"Failed to load image: {path}")
            return
        out = self.process_frame(frame, fps=None)
        if self.show_result:
            out = self.resize_display(out)
            cv2.imshow("Keyhole + Lockfoot", out)
            cv2.waitKey(0)
            cv2.destroyAllWindows()

    # --------- 视频检测 ----------
    def detect_video(self, source):
        cap = cv2.VideoCapture(source)
        if not cap.isOpened():
            rospy.logerr(f"Cannot open video/camera source: {source}")
            return

        prev_time = time.time()
        fps = 0.0

        while not rospy.is_shutdown():
            ret, frame = cap.read()
            if not ret:
                break

            # FPS计算
            now_time = time.time()
            fps = 1.0 / (now_time - prev_time)
            prev_time = now_time

            out = self.process_frame(frame, fps)

            if self.show_result:
                out = self.resize_display(out)
                cv2.imshow("Keyhole + Lockfoot", out)
                if cv2.waitKey(1) & 0xFF == 27:
                    break

        cap.release()
        if self.show_result:
            cv2.destroyAllWindows()

    # --------- 核心处理逻辑 ----------
    def process_frame(self, frame, fps=None):
        h, w = frame.shape[:2]
        draw = frame.copy()

        # 1) YOLO 检测锁孔
        keyhole_box, keyhole_conf = None, 0.0
        yolo_res = self.model(frame)
        dets = yolo_res[0].boxes
        if dets is not None and len(dets) > 0:
            for box in dets:
                cls_id = int(box.cls)
                label = yolo_res[0].names[cls_id]
                if label.lower() != "keyhole":
                    continue
                x1, y1, x2, y2 = map(int, box.xyxy[0])
                keyhole_box  = (x1, y1, x2, y2)
                keyhole_conf = float(box.conf)
                break

        keyhole_cx = keyhole_cy = keyhole_w = keyhole_h = 0.0
        if keyhole_box:
            x1, y1, x2, y2 = keyhole_box
            keyhole_cx, keyhole_cy = (x1 + x2) / 2.0, (y1 + y2) / 2.0
            keyhole_w, keyhole_h = x2 - x1, y2 - y1
            cv2.rectangle(draw, (x1, y1), (x2, y2), (0, 255, 0), 2)
            cv2.putText(draw, f"keyhole {keyhole_conf:.2f}", (x1, max(0, y1 - 6)),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)
            # 发布锁孔结果
            msg1 = KeyholeResult()
            msg1.center_x, msg1.center_y = float(keyhole_cx), float(keyhole_cy)
            msg1.width, msg1.height = float(keyhole_w), float(keyhole_h)
            msg1.confidence = float(keyhole_conf)
            msg1.source_camera = self.mode
            self.result_pub.publish(msg1)

        # 2) 模板匹配锁脚
        lockfoot_box, lockfoot_score = None, 0.0
        if self.use_template and self.template is not None:
            rx, ry, rw, rh = self._sanitize_roi(w, h, self.roi_x, self.roi_y, self.roi_w, self.roi_h)
            roi = frame[ry:ry+rh, rx:rx+rw]
            gray = cv2.cvtColor(roi, cv2.COLOR_BGR2GRAY)
            res = cv2.matchTemplate(gray, self.template, cv2.TM_CCOEFF_NORMED)
            _, maxVal, _, maxLoc = cv2.minMaxLoc(res)
            if maxVal >= self.tm_threshold:
                startX, startY = maxLoc
                endX, endY = startX + self.tW, startY + self.tH
                x1, y1 = rx + startX, ry + startY
                x2, y2 = rx + endX, ry + endY
                lockfoot_box = (x1, y1, x2, y2)
                lockfoot_score = float(maxVal)

        lockfoot_cx = lockfoot_cy = lockfoot_w = lockfoot_h = 0.0
        dx_pixels = dy_pixels = 0.0
        if lockfoot_box:
            x1, y1, x2, y2 = lockfoot_box
            lockfoot_cx, lockfoot_cy = (x1 + x2) / 2.0, (y1 + y2) / 2.0
            lockfoot_w, lockfoot_h = x2 - x1, y2 - y1
            cv2.rectangle(draw, (x1, y1), (x2, y2), (255, 0, 0), 2)
            cv2.putText(draw, f"lockfoot {lockfoot_score:.2f}", (x1, max(0, y1 - 6)),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (255, 0, 0), 2)

        # 3) 计算并绘制差值
        if keyhole_box and lockfoot_box:
            dx_pixels = lockfoot_cx - keyhole_cx
            dy_pixels = lockfoot_cy - keyhole_cy
            cv2.circle(draw, (int(keyhole_cx), int(keyhole_cy)), 5, (0, 255, 0), -1)
            cv2.circle(draw, (int(lockfoot_cx), int(lockfoot_cy)), 5, (255, 0, 0), -1)
            cv2.line(draw, (int(keyhole_cx), int(keyhole_cy)),
                           (int(lockfoot_cx), int(lockfoot_cy)), (0, 255, 255), 2)
            mid_x, mid_y = int((keyhole_cx + lockfoot_cx) / 2.0), int((keyhole_cy + lockfoot_cy) / 2.0)
            cv2.putText(draw, f"dx={dx_pixels:.1f}px dy={dy_pixels:.1f}px", (mid_x, mid_y),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 255), 2)

        # 4) FPS显示
        if fps is not None:
            cv2.putText(draw, f"FPS: {fps:.1f}", (10, 30),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 255, 0), 2)

        # 5) 发布组合结果
        pair = KeyholePairResult()
        pair.keyhole_cx = float(keyhole_cx)
        pair.keyhole_cy = float(keyhole_cy)
        pair.keyhole_w  = float(keyhole_w)
        pair.keyhole_h  = float(keyhole_h)
        pair.keyhole_conf = float(keyhole_conf)

        pair.lockfoot_cx = float(lockfoot_cx)
        pair.lockfoot_cy = float(lockfoot_cy)
        pair.lockfoot_w  = float(lockfoot_w)
        pair.lockfoot_h  = float(lockfoot_h)
        pair.lockfoot_score = float(lockfoot_score)

        pair.dx_pixels = float(dx_pixels)
        pair.dy_pixels = float(dy_pixels)
        pair.source_mode = self.mode
        self.pair_pub.publish(pair)

        return draw

    # ---------- 缩放显示 ----------
    def resize_display(self, frame):
        disp = frame.copy()
        if self.display_width > 0 and self.display_height > 0:
            disp = cv2.resize(disp, (self.display_width, self.display_height))
        elif self.display_scale != 1.0:
            disp = cv2.resize(disp, None, fx=self.display_scale, fy=self.display_scale)
        return disp

    # ---------- ROI合法化 ----------
    def _sanitize_roi(self, W, H, x, y, w, h):
        if w <= 0 or h <= 0:
            return 0, 0, W, H
        x = max(0, min(W - 1, x))
        y = max(0, min(H - 1, y))
        w = max(1, min(W - x, w))
        h = max(1, min(H - y, h))
        return x, y, w, h


if __name__ == '__main__':
    try:
        node = KeyholeDetectorNode()
        rospy.spin()
    except rospy.ROSInterruptException:
        pass
