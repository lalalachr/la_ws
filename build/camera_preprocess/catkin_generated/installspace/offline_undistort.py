#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
import cv2
import numpy as np
import os

"""
离线去畸变节点（基于 fisheye 模型）

参数：
  ~image_path   : 输入原始图像路径
  ~K_path       : 内参矩阵 K.npy 路径
  ~D_path       : 畸变参数 D.npy 路径
  ~output_path  : 输出图像路径（文件名）
  ~scale        : 焦距缩放系数，默认 1.0（<1 视野更大，>1 视野更小）
"""

def offline_undistort():
    rospy.init_node("offline_undistort")

    image_path  = rospy.get_param("~image_path", "")
    K_path      = rospy.get_param("~K_path", "")
    D_path      = rospy.get_param("~D_path", "")
    output_path = rospy.get_param("~output_path", "")
    scale       = rospy.get_param("~scale", 1.0)

    if not os.path.exists(image_path):
        rospy.logerr("Image path not exists: {}".format(image_path))
        return
    if not os.path.exists(K_path) or not os.path.exists(D_path):
        rospy.logerr("K_path or D_path not exists!")
        return

    if output_path == "":
        # 默认输出到输入图像同目录，加后缀
        base, ext = os.path.splitext(image_path)
        output_path = base + "_undistort" + ext

    # 读取图像、内参、畸变参数
    img = cv2.imread(image_path)
    if img is None:
        rospy.logerr("Failed to read image: {}".format(image_path))
        return

    K = np.load(K_path)
    D = np.load(D_path)

    h, w = img.shape[:2]
    rospy.loginfo("Input image size: {}x{}".format(w, h))

    # 可选：调整新的内参（缩放焦距，控制视野范围）
    K_new = K.copy()
    K_new[0, 0] *= scale
    K_new[1, 1] *= scale

    # 也可以进一步用 estimateNewCameraMatrixForUndistortRectify 自动算 K_new
    # K_new = cv2.fisheye.estimateNewCameraMatrixForUndistortRectify(
    #     K, D, (w, h), np.eye(3), balance=0.0
    # )

    # 生成重映射表并去畸变
    map1, map2 = cv2.fisheye.initUndistortRectifyMap(
        K, D, np.eye(3), K_new, (w, h), cv2.CV_16SC2
    )
    undistorted = cv2.remap(img, map1, map2, interpolation=cv2.INTER_LINEAR)

    # 保存结果
    cv2.imwrite(output_path, undistorted)
    rospy.loginfo("Saved undistorted image to: {}".format(output_path))

    rospy.loginfo("Offline undistortion finished.")

if __name__ == "__main__":
    offline_undistort()
