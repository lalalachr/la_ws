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
    table = np.array([(i / 255.0) ** inv * 255 for i in range(256)]).astype("uint8")
    return cv2.LUT(img, table)


def white_balance(img):
    result = cv2.xphoto.createSimpleWB()
    return result.balanceWhite(img)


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
    
    img_dir = rospy.get_param("~image_dir", "")
    output_dir = rospy.get_param("~output_dir", "")

    if not os.path.exists(output_dir):
        os.makedirs(output_dir)

    images = sorted(glob.glob(os.path.join(img_dir, "*.jpg")))
    images += sorted(glob.glob(os.path.join(img_dir, "*.png")))

    if len(images) == 0:
        rospy.logerr("No images found!")
        return

    rospy.loginfo("Found {} images".format(len(images)))

    enhanced_frames = []  # For temporal avg

    for idx, fname in enumerate(images):
        img = cv2.imread(fname)
        base = os.path.splitext(os.path.basename(fname))[0]

        # 1) CLAHE
        clahe_img = clahe_enhance(img)
        cv2.imwrite(os.path.join(output_dir, base + "_1_CLAHE.jpg"), clahe_img)

        # 2) Gamma Correction
        gamma_img = gamma_correction(clahe_img, gamma=1.2)
        cv2.imwrite(os.path.join(output_dir, base + "_2_Gamma.jpg"), gamma_img)

        # 3) White Balance
        wb_img = white_balance(gamma_img)
        cv2.imwrite(os.path.join(output_dir, base + "_3_WB.jpg"), wb_img)

        # 4) Bilateral Filter
        bi_img = bilateral_filter(wb_img)
        cv2.imwrite(os.path.join(output_dir, base + "_4_Bilateral.jpg"), bi_img)

        enhanced_frames.append(bi_img)

    # 5) Temporal averaging over entire sequence
    final_img = temporal_mean(enhanced_frames)
    if final_img is not None:
        cv2.imwrite(os.path.join(output_dir, "final_temporal_average.jpg"), final_img)

    rospy.loginfo("Offline enhancement finished!")

if __name__ == "__main__":
    offline_enhance()
