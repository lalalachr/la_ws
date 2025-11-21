;; Auto-generated. Do not edit!


(when (boundp 'keyhole_detector::KeyholePairResult)
  (if (not (find-package "KEYHOLE_DETECTOR"))
    (make-package "KEYHOLE_DETECTOR"))
  (shadow 'KeyholePairResult (find-package "KEYHOLE_DETECTOR")))
(unless (find-package "KEYHOLE_DETECTOR::KEYHOLEPAIRRESULT")
  (make-package "KEYHOLE_DETECTOR::KEYHOLEPAIRRESULT"))

(in-package "ROS")
;;//! \htmlinclude KeyholePairResult.msg.html


(defclass keyhole_detector::KeyholePairResult
  :super ros::object
  :slots (_keyhole_cx _keyhole_cy _keyhole_w _keyhole_h _keyhole_conf _lock_cx _lock_cy _lock_w _lock_h _lock_conf _lockfoot_cx _lockfoot_cy _lockfoot_w _lockfoot_h _lockfoot_score _dx_pixels _dy_pixels _source_mode ))

(defmethod keyhole_detector::KeyholePairResult
  (:init
   (&key
    ((:keyhole_cx __keyhole_cx) 0.0)
    ((:keyhole_cy __keyhole_cy) 0.0)
    ((:keyhole_w __keyhole_w) 0.0)
    ((:keyhole_h __keyhole_h) 0.0)
    ((:keyhole_conf __keyhole_conf) 0.0)
    ((:lock_cx __lock_cx) 0.0)
    ((:lock_cy __lock_cy) 0.0)
    ((:lock_w __lock_w) 0.0)
    ((:lock_h __lock_h) 0.0)
    ((:lock_conf __lock_conf) 0.0)
    ((:lockfoot_cx __lockfoot_cx) 0.0)
    ((:lockfoot_cy __lockfoot_cy) 0.0)
    ((:lockfoot_w __lockfoot_w) 0.0)
    ((:lockfoot_h __lockfoot_h) 0.0)
    ((:lockfoot_score __lockfoot_score) 0.0)
    ((:dx_pixels __dx_pixels) 0.0)
    ((:dy_pixels __dy_pixels) 0.0)
    ((:source_mode __source_mode) "")
    )
   (send-super :init)
   (setq _keyhole_cx (float __keyhole_cx))
   (setq _keyhole_cy (float __keyhole_cy))
   (setq _keyhole_w (float __keyhole_w))
   (setq _keyhole_h (float __keyhole_h))
   (setq _keyhole_conf (float __keyhole_conf))
   (setq _lock_cx (float __lock_cx))
   (setq _lock_cy (float __lock_cy))
   (setq _lock_w (float __lock_w))
   (setq _lock_h (float __lock_h))
   (setq _lock_conf (float __lock_conf))
   (setq _lockfoot_cx (float __lockfoot_cx))
   (setq _lockfoot_cy (float __lockfoot_cy))
   (setq _lockfoot_w (float __lockfoot_w))
   (setq _lockfoot_h (float __lockfoot_h))
   (setq _lockfoot_score (float __lockfoot_score))
   (setq _dx_pixels (float __dx_pixels))
   (setq _dy_pixels (float __dy_pixels))
   (setq _source_mode (string __source_mode))
   self)
  (:keyhole_cx
   (&optional __keyhole_cx)
   (if __keyhole_cx (setq _keyhole_cx __keyhole_cx)) _keyhole_cx)
  (:keyhole_cy
   (&optional __keyhole_cy)
   (if __keyhole_cy (setq _keyhole_cy __keyhole_cy)) _keyhole_cy)
  (:keyhole_w
   (&optional __keyhole_w)
   (if __keyhole_w (setq _keyhole_w __keyhole_w)) _keyhole_w)
  (:keyhole_h
   (&optional __keyhole_h)
   (if __keyhole_h (setq _keyhole_h __keyhole_h)) _keyhole_h)
  (:keyhole_conf
   (&optional __keyhole_conf)
   (if __keyhole_conf (setq _keyhole_conf __keyhole_conf)) _keyhole_conf)
  (:lock_cx
   (&optional __lock_cx)
   (if __lock_cx (setq _lock_cx __lock_cx)) _lock_cx)
  (:lock_cy
   (&optional __lock_cy)
   (if __lock_cy (setq _lock_cy __lock_cy)) _lock_cy)
  (:lock_w
   (&optional __lock_w)
   (if __lock_w (setq _lock_w __lock_w)) _lock_w)
  (:lock_h
   (&optional __lock_h)
   (if __lock_h (setq _lock_h __lock_h)) _lock_h)
  (:lock_conf
   (&optional __lock_conf)
   (if __lock_conf (setq _lock_conf __lock_conf)) _lock_conf)
  (:lockfoot_cx
   (&optional __lockfoot_cx)
   (if __lockfoot_cx (setq _lockfoot_cx __lockfoot_cx)) _lockfoot_cx)
  (:lockfoot_cy
   (&optional __lockfoot_cy)
   (if __lockfoot_cy (setq _lockfoot_cy __lockfoot_cy)) _lockfoot_cy)
  (:lockfoot_w
   (&optional __lockfoot_w)
   (if __lockfoot_w (setq _lockfoot_w __lockfoot_w)) _lockfoot_w)
  (:lockfoot_h
   (&optional __lockfoot_h)
   (if __lockfoot_h (setq _lockfoot_h __lockfoot_h)) _lockfoot_h)
  (:lockfoot_score
   (&optional __lockfoot_score)
   (if __lockfoot_score (setq _lockfoot_score __lockfoot_score)) _lockfoot_score)
  (:dx_pixels
   (&optional __dx_pixels)
   (if __dx_pixels (setq _dx_pixels __dx_pixels)) _dx_pixels)
  (:dy_pixels
   (&optional __dy_pixels)
   (if __dy_pixels (setq _dy_pixels __dy_pixels)) _dy_pixels)
  (:source_mode
   (&optional __source_mode)
   (if __source_mode (setq _source_mode __source_mode)) _source_mode)
  (:serialization-length
   ()
   (+
    ;; float32 _keyhole_cx
    4
    ;; float32 _keyhole_cy
    4
    ;; float32 _keyhole_w
    4
    ;; float32 _keyhole_h
    4
    ;; float32 _keyhole_conf
    4
    ;; float32 _lock_cx
    4
    ;; float32 _lock_cy
    4
    ;; float32 _lock_w
    4
    ;; float32 _lock_h
    4
    ;; float32 _lock_conf
    4
    ;; float32 _lockfoot_cx
    4
    ;; float32 _lockfoot_cy
    4
    ;; float32 _lockfoot_w
    4
    ;; float32 _lockfoot_h
    4
    ;; float32 _lockfoot_score
    4
    ;; float32 _dx_pixels
    4
    ;; float32 _dy_pixels
    4
    ;; string _source_mode
    4 (length _source_mode)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _keyhole_cx
       (sys::poke _keyhole_cx (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _keyhole_cy
       (sys::poke _keyhole_cy (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _keyhole_w
       (sys::poke _keyhole_w (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _keyhole_h
       (sys::poke _keyhole_h (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _keyhole_conf
       (sys::poke _keyhole_conf (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lock_cx
       (sys::poke _lock_cx (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lock_cy
       (sys::poke _lock_cy (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lock_w
       (sys::poke _lock_w (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lock_h
       (sys::poke _lock_h (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lock_conf
       (sys::poke _lock_conf (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lockfoot_cx
       (sys::poke _lockfoot_cx (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lockfoot_cy
       (sys::poke _lockfoot_cy (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lockfoot_w
       (sys::poke _lockfoot_w (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lockfoot_h
       (sys::poke _lockfoot_h (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _lockfoot_score
       (sys::poke _lockfoot_score (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _dx_pixels
       (sys::poke _dx_pixels (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _dy_pixels
       (sys::poke _dy_pixels (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; string _source_mode
       (write-long (length _source_mode) s) (princ _source_mode s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _keyhole_cx
     (setq _keyhole_cx (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _keyhole_cy
     (setq _keyhole_cy (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _keyhole_w
     (setq _keyhole_w (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _keyhole_h
     (setq _keyhole_h (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _keyhole_conf
     (setq _keyhole_conf (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lock_cx
     (setq _lock_cx (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lock_cy
     (setq _lock_cy (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lock_w
     (setq _lock_w (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lock_h
     (setq _lock_h (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lock_conf
     (setq _lock_conf (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lockfoot_cx
     (setq _lockfoot_cx (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lockfoot_cy
     (setq _lockfoot_cy (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lockfoot_w
     (setq _lockfoot_w (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lockfoot_h
     (setq _lockfoot_h (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _lockfoot_score
     (setq _lockfoot_score (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _dx_pixels
     (setq _dx_pixels (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _dy_pixels
     (setq _dy_pixels (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; string _source_mode
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _source_mode (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(setf (get keyhole_detector::KeyholePairResult :md5sum-) "7b76ca3bbbca161f6b4f02413714db01")
(setf (get keyhole_detector::KeyholePairResult :datatype-) "keyhole_detector/KeyholePairResult")
(setf (get keyhole_detector::KeyholePairResult :definition-)
      "# ----------------------------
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

")



(provide :keyhole_detector/KeyholePairResult "7b76ca3bbbca161f6b4f02413714db01")


