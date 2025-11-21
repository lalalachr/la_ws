#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
from ultralytics import YOLO
from std_msgs.msg import String
from keyhole_detector.msg import KeyholeResult
import cv2
import os

class KeyholeDetectorNode:
    def __init__(self):
        rospy.init_node('keyhole_detector_node', anonymous=True)

        # --- 参数区 ---
        self.model_path = rospy.get_param("~model_path", "/home/lala/best.pt")
        self.mode = rospy.get_param("~mode", "image")       # camera / video / image
        self.camera_url = rospy.get_param("~camera_url", "")
        self.video_path = rospy.get_param("~video_path", "")
        self.image_path = rospy.get_param("~image_path", "")
        self.show_result = rospy.get_param("~show_result", True)

        # --- 模型初始化 ---
        rospy.loginfo(f"[KeyholeDetector] Loading model: {self.model_path}")
        self.model = YOLO(self.model_path)

        # --- ROS接口 ---
        self.result_pub = rospy.Publisher('/keyhole_result', KeyholeResult, queue_size=1)
        self.cmd_sub = rospy.Subscriber('/keyhole_detect_cmd', String, self.cmd_callback)

        rospy.loginfo(f"[KeyholeDetector] Node started, mode={self.mode}, show_result={self.show_result}")

    def cmd_callback(self, msg):
        command = msg.data.strip().lower()
        if command != "start":
            rospy.logwarn(f"Unknown command: {command}")
            return

        rospy.loginfo("Received detection command.")

        if self.mode == "image":
            self.detect_image(self.image_path)
        elif self.mode == "video":
            self.detect_video(self.video_path)
        elif self.mode == "camera":
            self.detect_video(self.camera_url)  # 相机与视频使用同一处理函数
        else:
            rospy.logerr(f"Unsupported mode: {self.mode}")

    def detect_image(self, path):
        if not os.path.exists(path):
            rospy.logerr(f"Image not found: {path}")
            return
        frame = cv2.imread(path)
        if frame is None:
            rospy.logerr(f"Failed to load image: {path}")
            return
        frame = self.process_frame(frame)
        if self.show_result:
            cv2.imshow("Keyhole Detection - Image", frame)
            cv2.waitKey(0)
            cv2.destroyAllWindows()

    def detect_video(self, source):
        cap = cv2.VideoCapture(source)
        if not cap.isOpened():
            rospy.logerr(f"Cannot open video/camera source: {source}")
            return

        rospy.loginfo(f"[KeyholeDetector] Start detection on {source}")

        while not rospy.is_shutdown():
            ret, frame = cap.read()
            if not ret:
                break
            frame = self.process_frame(frame)
            if self.show_result:
                cv2.imshow("Keyhole Detection - Video", frame)
                if cv2.waitKey(1) & 0xFF == 27:  # ESC退出
                    break

        cap.release()
        if self.show_result:
            cv2.destroyAllWindows()

    def process_frame(self, frame):
        results = self.model(frame)
        detections = results[0].boxes
        if detections is None or len(detections) == 0:
            rospy.loginfo_throttle(5, "No keyhole detected.")
            return frame

        for box in detections:
            cls_id = int(box.cls)
            label = results[0].names[cls_id]
            if label != "keyhole":
                continue

            x1, y1, x2, y2 = map(int, box.xyxy[0])
            conf = float(box.conf)
            cx = (x1 + x2) / 2
            cy = (y1 + y2) / 2
            w = x2 - x1
            h = y2 - y1

            # 发布检测结果
            result = KeyholeResult()
            result.center_x = float(cx)
            result.center_y = float(cy)
            result.width = float(w)
            result.height = float(h)
            result.confidence = conf
            result.source_camera = self.mode
            self.result_pub.publish(result)

            # 绘制检测框
            if self.show_result:
                cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
                text = f"{label} {conf:.2f}"
                cv2.putText(frame, text, (x1, y1 - 5),
                            cv2.FONT_HERSHEY_SIMPLEX, 0.6, (0, 255, 0), 2)
            rospy.loginfo_throttle(2, f"[Keyhole] ({cx:.1f},{cy:.1f}) size=({w:.1f},{h:.1f}) conf={conf:.2f}")
            break

        return frame


if __name__ == '__main__':
    try:
        node = KeyholeDetectorNode()
        rospy.spin()
    except rospy.ROSInterruptException:
        pass
