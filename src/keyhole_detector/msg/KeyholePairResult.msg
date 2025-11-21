# ----------------------------
# Keyhole 检测信息
# ----------------------------
float32 keyhole_cx
float32 keyhole_cy
float32 keyhole_w
float32 keyhole_h
float32 keyhole_conf

# ----------------------------
# Lock (吊具锁) 检测信息
# ----------------------------
float32 lock_cx
float32 lock_cy
float32 lock_w
float32 lock_h
float32 lock_conf

# ----------------------------
# 旧锁脚 (lockfoot) 信息 (可选保留，兼容之前的节点)
# ----------------------------
float32 lockfoot_cx
float32 lockfoot_cy
float32 lockfoot_w
float32 lockfoot_h
float32 lockfoot_score

# ----------------------------
# 两中心点的水平距离（像素）
# ----------------------------
float32 dx_pixels
float32 dy_pixels   # Y轴差（新增）

# ----------------------------
# 来源信息（模式或相机）
# ----------------------------
string source_mode
