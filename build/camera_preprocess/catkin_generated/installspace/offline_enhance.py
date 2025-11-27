#!/usr/bin/env python3
# -*- coding: utf-8 -*-

import rospy
import cv2
import numpy as np
import os
import glob

def clahe_enhance(img):
    lab = cv2.cvtColor(img, cv2.COLOR_BGR2LAB)
    l, a, b = cv2.split(lab)
    clahe = cv2.createCLAHE(clipLimit=2.0, tileGridSize=(8,8))
    l2 = clahe.apply(l)
    lab = cv2.merge([l2, a, b])
    return cv2.cvtColor(lab, cv2.COLOR_LAB2BGR)

def gamma_correction(img, gamma=1.2):
    inv = 1.0 / gamma
    table = np.array([(i / 255.0) ** inv * 255 for i in range(256)], dtype=np.uint8)
    return cv2.LUT(img, table)

def white_balance(img):
    wb = cv2.xphoto.createSimpleWB()
    return wb.balanceWhite(img)

def bilateral_filter(img):
    return cv2.bilateralFilter(img, d=7, sigmaColor=100, sigmaSpace=100)

def temporal_mean(frames):
    if len(frames) == 0:
        return None
    acc = np.zeros_like(frames[0], dtype=np.float32)
    for f in frames:
        acc += f.astype(np.float32)
    return (acc / len(frames)).astype(np.uint8)


def offline_enhance():
    rospy.init_node("offline_image_enhance")

    # ========= I/O paths =========
    img_dir = rospy.get_param("~image_dir", "")
    output_dir = rospy.get_param("~output_dir", "")

    # NEW: single image mode
    use_single_image = rospy.get_param("~use_single_image", False)
    single_image_path = rospy.get_param("~single_image", "")

    # ========= Enhancement switches =========
    use_clahe       = rospy.get_param("~use_clahe", True)
    use_gamma       = rospy.get_param("~use_gamma", True)
    use_wb          = rospy.get_param("~use_white_balance", True)
    use_bilateral   = rospy.get_param("~use_bilateral", True)
    use_temporal    = rospy.get_param("~use_temporal_mean", False)  # off by default

    if not os.path.exists(output_dir):
        os.makedirs(output_dir)

    # ========= Load images =========
    images = []

    if use_single_image:
        if os.path.exists(single_image_path):
            images = [single_image_path]
            rospy.loginfo("Using single image: {}".format(single_image_path))
        else:
            rospy.logerr("Single image not found: {}".format(single_image_path))
            return
    else:
        images = sorted(glob.glob(os.path.join(img_dir, "*.jpg")))
        images += sorted(glob.glob(os.path.join(img_dir, "*.png")))
        if len(images) == 0:
            rospy.logerr("No images found in directory: {}".format(img_dir))
            return
        rospy.loginfo("Found {} images in folder".format(len(images)))

    enhanced_frames = []

    # ========= Processing loop =========
    for fname in images:
        img = cv2.imread(fname)
        base = os.path.splitext(os.path.basename(fname))[0]

        step_img = img.copy()
        step_id = 1

        # ========== 1) CLAHE ==========
        if use_clahe:
            step_img = clahe_enhance(step_img)
            cv2.imwrite(os.path.join(output_dir, f"{base}_{step_id}_CLAHE.jpg"), step_img)
            step_id += 1

        # ========== 2) GAMMA ==========
        if use_gamma:
            step_img = gamma_correction(step_img, gamma=1.2)
            cv2.imwrite(os.path.join(output_dir, f"{base}_{step_id}_Gamma.jpg"), step_img)
            step_id += 1

        # ========== 3) WHITE BALANCE ==========
        if use_wb:
            step_img = white_balance(step_img)
            cv2.imwrite(os.path.join(output_dir, f"{base}_{step_id}_WB.jpg"), step_img)
            step_id += 1

        # ========== 4) BILATERAL FILTER ==========
        if use_bilateral:
            step_img = bilateral_filter(step_img)
            cv2.imwrite(os.path.join(output_dir, f"{base}_{step_id}_Bilateral.jpg"), step_img)
            step_id += 1

        enhanced_frames.append(step_img)

    # ========== 5) TEMPORAL AVERAGE ==========
    if use_temporal:
        final_img = temporal_mean(enhanced_frames)
        if final_img is not None:
            cv2.imwrite(os.path.join(output_dir, "final_temporal_average.jpg"), final_img)

    rospy.loginfo("Offline enhancement finished!")


if __name__ == "__main__":
    offline_enhance()
