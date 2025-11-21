;; Auto-generated. Do not edit!


(when (boundp 'keyhole_detector::ControllerState)
  (if (not (find-package "KEYHOLE_DETECTOR"))
    (make-package "KEYHOLE_DETECTOR"))
  (shadow 'ControllerState (find-package "KEYHOLE_DETECTOR")))
(unless (find-package "KEYHOLE_DETECTOR::CONTROLLERSTATE")
  (make-package "KEYHOLE_DETECTOR::CONTROLLERSTATE"))

(in-package "ROS")
;;//! \htmlinclude ControllerState.msg.html


(defclass keyhole_detector::ControllerState
  :super ros::object
  :slots (_state _info ))

(defmethod keyhole_detector::ControllerState
  (:init
   (&key
    ((:state __state) "")
    ((:info __info) "")
    )
   (send-super :init)
   (setq _state (string __state))
   (setq _info (string __info))
   self)
  (:state
   (&optional __state)
   (if __state (setq _state __state)) _state)
  (:info
   (&optional __info)
   (if __info (setq _info __info)) _info)
  (:serialization-length
   ()
   (+
    ;; string _state
    4 (length _state)
    ;; string _info
    4 (length _info)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; string _state
       (write-long (length _state) s) (princ _state s)
     ;; string _info
       (write-long (length _info) s) (princ _info s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; string _state
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _state (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;; string _info
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _info (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(setf (get keyhole_detector::ControllerState :md5sum-) "b3603cfacbd4ecb4e38e97b092f4022c")
(setf (get keyhole_detector::ControllerState :datatype-) "keyhole_detector/ControllerState")
(setf (get keyhole_detector::ControllerState :definition-)
      "# 控制器状态：OFF / HORIZ / VERT / DONE / MANUAL
string state

# 简要提示信息（例如：等待开始、水平对齐中、垂直下降中、已完成…）
string info

")



(provide :keyhole_detector/ControllerState "b3603cfacbd4ecb4e38e97b092f4022c")


