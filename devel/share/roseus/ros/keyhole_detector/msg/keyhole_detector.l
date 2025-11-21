;; Auto-generated. Do not edit!


(when (boundp 'keyhole_detector::keyhole_detector)
  (if (not (find-package "KEYHOLE_DETECTOR"))
    (make-package "KEYHOLE_DETECTOR"))
  (shadow 'keyhole_detector (find-package "KEYHOLE_DETECTOR")))
(unless (find-package "KEYHOLE_DETECTOR::KEYHOLE_DETECTOR")
  (make-package "KEYHOLE_DETECTOR::KEYHOLE_DETECTOR"))

(in-package "ROS")
;;//! \htmlinclude keyhole_detector.msg.html


(defclass keyhole_detector::keyhole_detector
  :super ros::object
  :slots (_center_x _center_y _width _height _confidence _source_camera ))

(defmethod keyhole_detector::keyhole_detector
  (:init
   (&key
    ((:center_x __center_x) 0.0)
    ((:center_y __center_y) 0.0)
    ((:width __width) 0.0)
    ((:height __height) 0.0)
    ((:confidence __confidence) 0.0)
    ((:source_camera __source_camera) "")
    )
   (send-super :init)
   (setq _center_x (float __center_x))
   (setq _center_y (float __center_y))
   (setq _width (float __width))
   (setq _height (float __height))
   (setq _confidence (float __confidence))
   (setq _source_camera (string __source_camera))
   self)
  (:center_x
   (&optional __center_x)
   (if __center_x (setq _center_x __center_x)) _center_x)
  (:center_y
   (&optional __center_y)
   (if __center_y (setq _center_y __center_y)) _center_y)
  (:width
   (&optional __width)
   (if __width (setq _width __width)) _width)
  (:height
   (&optional __height)
   (if __height (setq _height __height)) _height)
  (:confidence
   (&optional __confidence)
   (if __confidence (setq _confidence __confidence)) _confidence)
  (:source_camera
   (&optional __source_camera)
   (if __source_camera (setq _source_camera __source_camera)) _source_camera)
  (:serialization-length
   ()
   (+
    ;; float32 _center_x
    4
    ;; float32 _center_y
    4
    ;; float32 _width
    4
    ;; float32 _height
    4
    ;; float32 _confidence
    4
    ;; string _source_camera
    4 (length _source_camera)
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _center_x
       (sys::poke _center_x (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _center_y
       (sys::poke _center_y (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _width
       (sys::poke _width (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _height
       (sys::poke _height (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _confidence
       (sys::poke _confidence (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; string _source_camera
       (write-long (length _source_camera) s) (princ _source_camera s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _center_x
     (setq _center_x (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _center_y
     (setq _center_y (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _width
     (setq _width (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _height
     (setq _height (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _confidence
     (setq _confidence (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; string _source_camera
     (let (n) (setq n (sys::peek buf ptr- :integer)) (incf ptr- 4) (setq _source_camera (subseq buf ptr- (+ ptr- n))) (incf ptr- n))
   ;;
   self)
  )

(setf (get keyhole_detector::keyhole_detector :md5sum-) "fb7bd7366a9f0798848b1e5c8b399677")
(setf (get keyhole_detector::keyhole_detector :datatype-) "keyhole_detector/keyhole_detector")
(setf (get keyhole_detector::keyhole_detector :definition-)
      "float32 center_x
float32 center_y
float32 width
float32 height
float32 confidence
string source_camera

")



(provide :keyhole_detector/keyhole_detector "fb7bd7366a9f0798848b1e5c8b399677")


