#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
from ultralytics import YOLO
from std_msgs.msg import String
from keyhole_detector.msg import KeyholePairResult
import cv2
import os
import time

class KeyDetectorNode:
    def __init__(self):
        rospy.init_node('key_detector_node', anonymous=True)

        # --- 参数区 ---
        self.model_path  = rospy.get_param("~model_path", "/home/lala/la_ws/src/keyhole_detector/model/best_key.pt")
        self.mode        = rospy.get_param("~mode", "image")  # camera / video / image
        self.camera_url  = rospy.get_param("~camera_url", "")
        self.video_path  = rospy.get_param("~video_path", "")
        self.image_path  = rospy.get_param("~image_path", "")
        self.show_result = rospy.get_param("~show_result", True)

        # --- 窗口显示尺寸与比例控制 ---
        self.display_scale  = float(rospy.get_param("~display_scale", 0.5))  # 比例缩放
        self.display_width  = int(rospy.get_param("~display_width", 0))      # 固定宽度
        self.display_height = int(rospy.get_param("~display_height", 0))     # 固定高度

        # --- 模型加载 ---
        rospy.loginfo(f"[KeyDetector] Loading model: {self.model_path}")
        self.model = YOLO(self.model_path)

        # --- ROS接口 ---
        self.pair_pub = rospy.Publisher('/key_pair_result', KeyholePairResult, queue_size=1)
        self.cmd_sub  = rospy.Subscriber('/key_detect_cmd', String, self.cmd_callback)

        rospy.loginfo(f"[KeyDetector] Node started, mode={self.mode}, show_result={self.show_result}")

    # ---------- 指令回调 ----------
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

    # ---------- 单张图片 ----------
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
            cv2.imshow("Keyhole + Key Detection", out)
            cv2.waitKey(0)
            cv2.destroyAllWindows()

    # ---------- 视频或相机 ----------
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

            # 计算FPS
            now_time = time.time()
            fps = 1.0 / (now_time - prev_time)
            prev_time = now_time

            out = self.process_frame(frame, fps)

            if self.show_result:
                out = self.resize_display(out)
                cv2.imshow("Keyhole + Key Detection", out)
                if cv2.waitKey(1) & 0xFF == 27:  # ESC退出
                    break

        cap.release()
        if self.show_result:
            cv2.destroyAllWindows()

    # ---------- 核心检测逻辑 ----------
    def process_frame(self, frame, fps=None):
        draw = frame.copy()
        h, w = frame.shape[:2]

        results = self.model(frame)
        boxes = results[0].boxes
        names = results[0].names

        keyhole_box, lock_box = None, None
        keyhole_conf, lock_conf = 0.0, 0.0

        if boxes is not None and len(boxes) > 0:
            for box in boxes:
                cls = int(box.cls)
                label = names[cls].lower()
                conf = float(box.conf)
                x1, y1, x2, y2 = map(int, box.xyxy[0])

                rospy.loginfo(f"[YOLO DETECT] {label} conf={conf:.2f}")

                if label == "keyhole":
                    keyhole_box, keyhole_conf = (x1, y1, x2, y2), conf
                elif label == "key":
                    lock_box, lock_conf = (x1, y1, x2, y2), conf

        # 提取中心点
        dx_pixels = dy_pixels = 0.0
        keyhole_cx = keyhole_cy = keyhole_w = keyhole_h = 0.0
        lock_cx = lock_cy = lock_w = lock_h = 0.0

        # Keyhole
        if keyhole_box:
            x1, y1, x2, y2 = keyhole_box
            keyhole_cx, keyhole_cy = (x1 + x2) / 2.0, (y1 + y2) / 2.0
            keyhole_w, keyhole_h = x2 - x1, y2 - y1
            cv2.rectangle(draw, (x1, y1), (x2, y2), (0, 255, 0), 2)
            cv2.putText(draw, f"keyhole {keyhole_conf:.2f}", (x1, y1 - 5),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)

        # Lock (key)
        if lock_box:
            x1, y1, x2, y2 = lock_box
            lock_cx, lock_cy = (x1 + x2) / 2.0, (y1 + y2) / 2.0
            lock_w, lock_h = x2 - x1, y2 - y1
            cv2.rectangle(draw, (x1, y1), (x2, y2), (255, 0, 0), 2)
            cv2.putText(draw, f"key {lock_conf:.2f}", (x1, y1 - 5),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.6, (255, 0, 0), 2)

        # 计算差值
        if keyhole_box and lock_box:
            dx_pixels = lock_cx - keyhole_cx
            dy_pixels = lock_cy - keyhole_cy

            cv2.circle(draw, (int(lock_cx), int(lock_cy)), 5, (255, 0, 0), -1)
            cv2.circle(draw, (int(keyhole_cx), int(keyhole_cy)), 5, (0, 255, 0), -1)
            cv2.line(draw, (int(keyhole_cx), int(keyhole_cy)),
                           (int(lock_cx), int(lock_cy)), (0, 255, 255), 2)
            mid_x = int((keyhole_cx + lock_cx)/2)
            mid_y = int((keyhole_cy + lock_cy)/2)
            cv2.putText(draw, f"dy={dy_pixels:.1f}px", (mid_x, mid_y),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.7, (0, 255, 255), 2)

        # FPS显示
        if fps is not None:
            cv2.putText(draw, f"FPS: {fps:.1f}", (10, 30),
                        cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 255, 0), 2)

        # 发布结果
        pair = KeyholePairResult()
        pair.keyhole_cx = float(keyhole_cx)
        pair.keyhole_cy = float(keyhole_cy)
        pair.keyhole_w  = float(keyhole_w)
        pair.keyhole_h  = float(keyhole_h)
        pair.keyhole_conf = float(keyhole_conf)

        pair.lock_cx = float(lock_cx)
        pair.lock_cy = float(lock_cy)
        pair.lock_w  = float(lock_w)
        pair.lock_h  = float(lock_h)
        pair.lock_conf = float(lock_conf)

        pair.dx_pixels = float(dx_pixels)
        pair.dy_pixels = float(dy_pixels)
        pair.source_mode = self.mode

        self.pair_pub.publish(pair)
        rospy.loginfo(f"[KeyDetector] dx={dx_pixels:.1f}px dy={dy_pixels:.1f}px FPS={fps:.1f}" if fps else "")

        return draw

    # ---------- 缩放显示窗口 ----------
    def resize_display(self, frame):
        """根据display_scale或固定尺寸调整窗口大小"""
        disp = frame.copy()
        if self.display_width > 0 and self.display_height > 0:
            disp = cv2.resize(disp, (self.display_width, self.display_height))
        elif self.display_scale != 1.0:
            disp = cv2.resize(disp, None, fx=self.display_scale, fy=self.display_scale)
        return disp


if __name__ == '__main__':
    try:
        node = KeyDetectorNode()
        rospy.spin()
    except rospy.ROSInterruptException:
        pass
