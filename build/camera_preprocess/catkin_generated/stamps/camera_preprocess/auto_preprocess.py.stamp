#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
import cv2
import numpy as np
import os
import time
import glob

# ====================
# 工具函数
# ====================

def apply_undistort(img, K, D, scale=1.0):
    h, w = img.shape[:2]
    K_new = K.copy()
    K_new[0,0] *= scale
    K_new[1,1] *= scale
    map1, map2 = cv2.fisheye.initUndistortRectifyMap(
        K, D, np.eye(3), K_new, (w, h), cv2.CV_16SC2
    )
    return cv2.remap(img, map1, map2, interpolation=cv2.INTER_LINEAR)


def apply_CLAHE(img):
    lab = cv2.cvtColor(img, cv2.COLOR_BGR2LAB)
    l, a, b = cv2.split(lab)
    clahe = cv2.createCLAHE(clipLimit=2.0, tileGridSize=(8,8))
    l2 = clahe.apply(l)
    lab = cv2.merge((l2, a, b))
    return cv2.cvtColor(lab, cv2.COLOR_LAB2BGR)


def apply_gamma(img, gamma=1.2):
    inv = 1.0 / gamma
    table = np.array([(i/255.0)**inv * 255 for i in range(256)]).astype("uint8")
    return cv2.LUT(img, table)


def apply_white_balance(img):
    wb = cv2.xphoto.createSimpleWB()
    return wb.balanceWhite(img)


def apply_bilateral(img):
    return cv2.bilateralFilter(img, d=7, sigmaColor=100, sigmaSpace=100)


# ====================
# 主类 AutoPreprocessor
# ====================
class AutoPreprocessor:
    
    def __init__(self):
        rospy.init_node("auto_preprocess", anonymous=True)

        # -------- 模式选择 ----------
        self.mode = rospy.get_param("~mode", "image")   # image / video / camera
        self.image_path = rospy.get_param("~image_path", "")
        self.video_path = rospy.get_param("~video_path", "")
        self.camera_url = rospy.get_param("~camera_url", "")

        # -------- 是否启用模块 ----------
        self.use_undistort   = rospy.get_param("~use_undistort", True)
        self.use_CLAHE       = rospy.get_param("~use_CLAHE", True)
        self.use_gamma       = rospy.get_param("~use_gamma", True)
        self.use_white       = rospy.get_param("~use_white", True)
        self.use_bilateral   = rospy.get_param("~use_bilateral", True)
        self.use_temporal    = rospy.get_param("~use_temporal", False)

        # -------- 标定参数 ----------
        self.K_path = rospy.get_param("~K_path", "")
        self.D_path = rospy.get_param("~D_path", "")
        self.scale  = rospy.get_param("~scale", 1.0)

        if self.K_path != "" and os.path.exists(self.K_path):
            self.K = np.load(self.K_path)
        else:
            self.K = None
        if self.D_path != "" and os.path.exists(self.D_path):
            self.D = np.load(self.D_path)
        else:
            self.D = None

        rospy.loginfo("[AutoPreprocess] Started, mode=%s" % self.mode)

    # =====================================================
    # 离线处理函数（对单张图：输出每一步的效果）
    # =====================================================
    def process_image(self):
        if not os.path.exists(self.image_path):
            rospy.logerr("Image not found: %s" % self.image_path)
            return

        base, ext = os.path.splitext(self.image_path)
        img = cv2.imread(self.image_path)

        if img is None:
            rospy.logerr("Failed to read image.")
            return

        out = img.copy()

        # 1. 去畸变
        if self.use_undistort and self.K is not None:
            out = apply_undistort(out, self.K, self.D, scale=self.scale)
            cv2.imwrite(base + "_1_undistort" + ext, out)

        # 2. CLAHE
        if self.use_CLAHE:
            out = apply_CLAHE(out)
            cv2.imwrite(base + "_2_CLAHE" + ext, out)

        # 3. Gamma
        if self.use_gamma:
            out = apply_gamma(out, gamma=1.2)
            cv2.imwrite(base + "_3_Gamma" + ext, out)

        # 4. 白平衡
        if self.use_white:
            out = apply_white_balance(out)
            cv2.imwrite(base + "_4_WB" + ext, out)

        # 5. 双边滤波
        if self.use_bilateral:
            out = apply_bilateral(out)
            cv2.imwrite(base + "_5_Bilateral" + ext, out)

        # 6. 最终输出
        cv2.imwrite(base + "_final" + ext, out)
        rospy.loginfo("[AutoPreprocess] Single image processing completed.")

    # =====================================================
    # 视频 / 相机流 实时处理
    # =====================================================
    def process_stream(self, source):

        cap = cv2.VideoCapture(source)
        if not cap.isOpened():
            rospy.logerr("Cannot open source: %s" % source)
            return

        temporal_buffer = []
        max_buf = 5

        while not rospy.is_shutdown():
            ret, frame = cap.read()
            if not ret:
                break

            out = frame.copy()

            if self.use_undistort and self.K is not None:
                out = apply_undistort(out, self.K, self.D, scale=self.scale)
            if self.use_CLAHE:
                out = apply_CLAHE(out)
            if self.use_gamma:
                out = apply_gamma(out)
            if self.use_white:
                out = apply_white_balance(out)
            if self.use_bilateral:
                out = apply_bilateral(out)

            # 时域平均
            if self.use_temporal:
                temporal_buffer.append(out)
                if len(temporal_buffer) > max_buf:
                    temporal_buffer.pop(0)
                out = np.mean(temporal_buffer, axis=0).astype(np.uint8)

            cv2.imshow("Auto Preprocess Realtime", out)
            if cv2.waitKey(1) & 0xFF == 27:  # ESC
                break

        cap.release()
        cv2.destroyAllWindows()

    # =====================================================
    # 主入口
    # =====================================================
    def run(self):
        if self.mode == "image":
            self.process_image()

        elif self.mode == "video":
            self.process_stream(self.video_path)

        elif self.mode == "camera":
            self.process_stream(self.camera_url)

        else:
            rospy.logerr("Unknown mode: %s" % self.mode)


if __name__ == "__main__":
    node = AutoPreprocessor()
    node.run()
