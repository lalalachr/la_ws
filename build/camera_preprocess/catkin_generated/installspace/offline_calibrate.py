#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
import cv2
import numpy as np
import os
import glob

from cv_bridge import CvBridge

"""
离线相机标定节点
输入：图片目录、棋盘格内角点数量、格子大小
输出：K.npy, D.npy 到指定输出目录
"""

def offline_calibrate():
    rospy.init_node('offline_camera_calibration')
    
    # --- 参数获取 ---
    img_dir = rospy.get_param("~image_dir", "")
    output_dir = rospy.get_param("~output_dir", "")
    checkerboard_x = rospy.get_param("~checkerboard_x", 12)    # 内角点列数
    checkerboard_y = rospy.get_param("~checkerboard_y", 9)     # 内角点行数
    square_size = rospy.get_param("~square_size", 0.03)        # 单位：米

    if img_dir == "" or not os.path.exists(img_dir):
        rospy.logerr("Image directory is invalid!")
        return
    
    if not os.path.exists(output_dir):
        os.makedirs(output_dir)

    # --- 准备数据 ---
    CHECKERBOARD = (checkerboard_x, checkerboard_y)

    # 棋盘格世界坐标
    objp = np.zeros((1, checkerboard_x * checkerboard_y, 3), np.float32)
    objp[0, :, :2] = np.mgrid[0:checkerboard_x, 0:checkerboard_y].T.reshape(-1, 2)
    objp *= square_size

    objpoints = []
    imgpoints = []

    images = sorted(glob.glob(os.path.join(img_dir, "*.jpg")))
    images += sorted(glob.glob(os.path.join(img_dir, "*.png")))

    if len(images) == 0:
        rospy.logerr("No images found in {}".format(img_dir))
        return

    rospy.loginfo("Found {} images, start detecting corners...".format(len(images)))

    for fname in images:
        img = cv2.imread(fname)
        gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)

        ret, corners = cv2.findChessboardCorners(
            gray, CHECKERBOARD,
            cv2.CALIB_CB_ADAPTIVE_THRESH + cv2.CALIB_CB_FAST_CHECK + cv2.CALIB_CB_NORMALIZE_IMAGE
        )

        if ret:
            corners_refined = cv2.cornerSubPix(
                gray, corners, (3, 3), (-1, -1),
                (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 30, 0.1)
            )
            objpoints.append(objp)
            imgpoints.append(corners_refined)
        else:
            rospy.logwarn("Chessboard NOT detected in {}".format(fname))

    rospy.loginfo("Detected corners in {} images.".format(len(objpoints)))

    # 如果太少会标定失败
    if len(objpoints) < 5:
        rospy.logerr("Not enough valid calibration images! Need > 5")
        return
    
    # --- fisheye 标定 ---
    h, w = gray.shape[:2]
    K = np.zeros((3, 3))
    D = np.zeros((4, 1))

    rospy.loginfo("Start fisheye calibration...")

    rms, _, _, _, _ = cv2.fisheye.calibrate(
        objpoints, imgpoints, (w, h),
        K, D, None, None,
        cv2.fisheye.CALIB_RECOMPUTE_EXTRINSIC +
        cv2.fisheye.CALIB_CHECK_COND +
        cv2.fisheye.CALIB_FIX_SKEW,
        (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 1e-6)
    )

    rospy.loginfo("Calibration finished. RMS error = {:.6f}".format(rms))

    # 保存结果
    np.save(os.path.join(output_dir, "K.npy"), K)
    np.save(os.path.join(output_dir, "D.npy"), D)

    rospy.loginfo("Saved K.npy and D.npy to {}".format(output_dir))
    rospy.loginfo("K = \n{}".format(K))
    rospy.loginfo("D = \n{}".format(D))

    rospy.loginfo("Offline calibration finished successfully!")

if __name__ == "__main__":
    offline_calibrate()
