;; Auto-generated. Do not edit!


(when (boundp 'keyhole_detector::ControlCommand)
  (if (not (find-package "KEYHOLE_DETECTOR"))
    (make-package "KEYHOLE_DETECTOR"))
  (shadow 'ControlCommand (find-package "KEYHOLE_DETECTOR")))
(unless (find-package "KEYHOLE_DETECTOR::CONTROLCOMMAND")
  (make-package "KEYHOLE_DETECTOR::CONTROLCOMMAND"))

(in-package "ROS")
;;//! \htmlinclude ControlCommand.msg.html


(defclass keyhole_detector::ControlCommand
  :super ros::object
  :slots (_horiz _vert _source ))

(defmethod keyhole_detector::ControlCommand
  (:init
   (&key
    ((:horiz __horiz) 0)
    ((:vert __vert) 0)
    ((:source __source) "")
    )
   (send-super :init)
   (setq _horiz (round __horiz))
   (setq _vert (round __vert))
   (setq _source (string __source))
   self)
  (:horiz
   (&optional __horiz)
   (if __horiz (setq _horiz __horiz)) _horiz)
  (:vert
   (&optional __vert)
   (if __vert (setq _vert __vert)) _vert)
  (:source
   (&optional __source)
   (if __source (setq _source __source)) _source)
  (:serialization-length
   ()
   (+
    ;; int8 _horiz
    1
    ;; int8 _vert
    1
    ;; string _source
    4 (length _source)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; int8 _horiz
       (write-byte _horiz s)
     ;; int8 _vert
       (write-byte _vert s)
     ;; string _source
       (write-long (length _source) s) (princ _source s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; int8 _horiz
     (setq _horiz (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _horiz 127) (setq _horiz (- _horiz 256)))
   ;; int8 _vert
     (setq _vert (sys::peek buf ptr- :char)) (incf ptr- 1)
     (if (> _vert 127) (setq _vert (- _vert 256)))
   ;; string _source
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _source (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(setf (get keyhole_detector::ControlCommand :md5sum-) "f913e98a85462d181bb999b583e63905")
(setf (get keyhole_detector::ControlCommand :datatype-) "keyhole_detector/ControlCommand")
(setf (get keyhole_detector::ControlCommand :definition-)
      "# 控制指令（数字量）
# 水平：-1 向左，0 停止，1 向右
# 垂直：-1 向下，0 停止，1 向上
int8 horiz
int8 vert

# 当前控制来源：auto / keyboard
string source

")



(provide :keyhole_detector/ControlCommand "f913e98a85462d181bb999b583e63905")


