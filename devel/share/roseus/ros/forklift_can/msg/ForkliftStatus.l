;; Auto-generated. Do not edit!


(when (boundp 'forklift_can::ForkliftStatus)
  (if (not (find-package "FORKLIFT_CAN"))
    (make-package "FORKLIFT_CAN"))
  (shadow 'ForkliftStatus (find-package "FORKLIFT_CAN")))
(unless (find-package "FORKLIFT_CAN::FORKLIFTSTATUS")
  (make-package "FORKLIFT_CAN::FORKLIFTSTATUS"))

(in-package "ROS")
;;//! \htmlinclude ForkliftStatus.msg.html


(defclass forklift_can::ForkliftStatus
  :super ros::object
  :slots (_battery_soc _battery_voltage_internal _battery_voltage_out _remote_control_mode _remote_heartbeat _spreader_left_extend_mm _spreader_right_extend_mm _spreader_side_shift_mm _mast_tilt_angle_deg _wheel_angle_deg _mast_height_mm _active_id ))

(defmethod forklift_can::ForkliftStatus
  (:init
   (&key
    ((:battery_soc __battery_soc) 0.0)
    ((:battery_voltage_internal __battery_voltage_internal) 0.0)
    ((:battery_voltage_out __battery_voltage_out) 0.0)
    ((:remote_control_mode __remote_control_mode) nil)
    ((:remote_heartbeat __remote_heartbeat) nil)
    ((:spreader_left_extend_mm __spreader_left_extend_mm) 0.0)
    ((:spreader_right_extend_mm __spreader_right_extend_mm) 0.0)
    ((:spreader_side_shift_mm __spreader_side_shift_mm) 0.0)
    ((:mast_tilt_angle_deg __mast_tilt_angle_deg) 0.0)
    ((:wheel_angle_deg __wheel_angle_deg) 0.0)
    ((:mast_height_mm __mast_height_mm) 0.0)
    ((:active_id __active_id) 0)
    )
   (send-super :init)
   (setq _battery_soc (float __battery_soc))
   (setq _battery_voltage_internal (float __battery_voltage_internal))
   (setq _battery_voltage_out (float __battery_voltage_out))
   (setq _remote_control_mode __remote_control_mode)
   (setq _remote_heartbeat __remote_heartbeat)
   (setq _spreader_left_extend_mm (float __spreader_left_extend_mm))
   (setq _spreader_right_extend_mm (float __spreader_right_extend_mm))
   (setq _spreader_side_shift_mm (float __spreader_side_shift_mm))
   (setq _mast_tilt_angle_deg (float __mast_tilt_angle_deg))
   (setq _wheel_angle_deg (float __wheel_angle_deg))
   (setq _mast_height_mm (float __mast_height_mm))
   (setq _active_id (round __active_id))
   self)
  (:battery_soc
   (&optional __battery_soc)
   (if __battery_soc (setq _battery_soc __battery_soc)) _battery_soc)
  (:battery_voltage_internal
   (&optional __battery_voltage_internal)
   (if __battery_voltage_internal (setq _battery_voltage_internal __battery_voltage_internal)) _battery_voltage_internal)
  (:battery_voltage_out
   (&optional __battery_voltage_out)
   (if __battery_voltage_out (setq _battery_voltage_out __battery_voltage_out)) _battery_voltage_out)
  (:remote_control_mode
   (&optional (__remote_control_mode :null))
   (if (not (eq __remote_control_mode :null)) (setq _remote_control_mode __remote_control_mode)) _remote_control_mode)
  (:remote_heartbeat
   (&optional (__remote_heartbeat :null))
   (if (not (eq __remote_heartbeat :null)) (setq _remote_heartbeat __remote_heartbeat)) _remote_heartbeat)
  (:spreader_left_extend_mm
   (&optional __spreader_left_extend_mm)
   (if __spreader_left_extend_mm (setq _spreader_left_extend_mm __spreader_left_extend_mm)) _spreader_left_extend_mm)
  (:spreader_right_extend_mm
   (&optional __spreader_right_extend_mm)
   (if __spreader_right_extend_mm (setq _spreader_right_extend_mm __spreader_right_extend_mm)) _spreader_right_extend_mm)
  (:spreader_side_shift_mm
   (&optional __spreader_side_shift_mm)
   (if __spreader_side_shift_mm (setq _spreader_side_shift_mm __spreader_side_shift_mm)) _spreader_side_shift_mm)
  (:mast_tilt_angle_deg
   (&optional __mast_tilt_angle_deg)
   (if __mast_tilt_angle_deg (setq _mast_tilt_angle_deg __mast_tilt_angle_deg)) _mast_tilt_angle_deg)
  (:wheel_angle_deg
   (&optional __wheel_angle_deg)
   (if __wheel_angle_deg (setq _wheel_angle_deg __wheel_angle_deg)) _wheel_angle_deg)
  (:mast_height_mm
   (&optional __mast_height_mm)
   (if __mast_height_mm (setq _mast_height_mm __mast_height_mm)) _mast_height_mm)
  (:active_id
   (&optional __active_id)
   (if __active_id (setq _active_id __active_id)) _active_id)
  (:serialization-length
   ()
   (+
    ;; float32 _battery_soc
    4
    ;; float32 _battery_voltage_internal
    4
    ;; float32 _battery_voltage_out
    4
    ;; bool _remote_control_mode
    1
    ;; bool _remote_heartbeat
    1
    ;; float32 _spreader_left_extend_mm
    4
    ;; float32 _spreader_right_extend_mm
    4
    ;; float32 _spreader_side_shift_mm
    4
    ;; float32 _mast_tilt_angle_deg
    4
    ;; float32 _wheel_angle_deg
    4
    ;; float32 _mast_height_mm
    4
    ;; uint32 _active_id
    4
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _battery_soc
       (sys::poke _battery_soc (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _battery_voltage_internal
       (sys::poke _battery_voltage_internal (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _battery_voltage_out
       (sys::poke _battery_voltage_out (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; bool _remote_control_mode
       (if _remote_control_mode (write-byte -1 s) (write-byte 0 s))
     ;; bool _remote_heartbeat
       (if _remote_heartbeat (write-byte -1 s) (write-byte 0 s))
     ;; float32 _spreader_left_extend_mm
       (sys::poke _spreader_left_extend_mm (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _spreader_right_extend_mm
       (sys::poke _spreader_right_extend_mm (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _spreader_side_shift_mm
       (sys::poke _spreader_side_shift_mm (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _mast_tilt_angle_deg
       (sys::poke _mast_tilt_angle_deg (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _wheel_angle_deg
       (sys::poke _wheel_angle_deg (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; float32 _mast_height_mm
       (sys::poke _mast_height_mm (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; uint32 _active_id
       (write-long _active_id s)
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _battery_soc
     (setq _battery_soc (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _battery_voltage_internal
     (setq _battery_voltage_internal (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _battery_voltage_out
     (setq _battery_voltage_out (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; bool _remote_control_mode
     (setq _remote_control_mode (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; bool _remote_heartbeat
     (setq _remote_heartbeat (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;; float32 _spreader_left_extend_mm
     (setq _spreader_left_extend_mm (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _spreader_right_extend_mm
     (setq _spreader_right_extend_mm (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _spreader_side_shift_mm
     (setq _spreader_side_shift_mm (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _mast_tilt_angle_deg
     (setq _mast_tilt_angle_deg (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _wheel_angle_deg
     (setq _wheel_angle_deg (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; float32 _mast_height_mm
     (setq _mast_height_mm (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; uint32 _active_id
     (setq _active_id (sys::peek buf ptr- :integer)) (incf ptr- 4)
   ;;
   self)
  )

(setf (get forklift_can::ForkliftStatus :md5sum-) "a14a0779d5ac9af6f264b26d5251443d")
(setf (get forklift_can::ForkliftStatus :datatype-) "forklift_can/ForkliftStatus")
(setf (get forklift_can::ForkliftStatus :definition-)
      "# ---------------- ID10 ----------------
float32 battery_soc
float32 battery_voltage_internal
float32 battery_voltage_out
# ---------------- ID11 ----------------
# ---------------- ID12 ----------------
# ---------------- ID13 ----------------
# ---------------- ID14 ----------------
# ---------------- ID15 ----------------
# ---------------- ID16 ----------------
# ---------------- ID17 ----------------
# ---------------- ID18 ----------------
# ---------------- ID19 ----------------
# ---------------- ID20 ----------------
# ---------------- ID21 ----------------
# ---------------- ID22 ----------------
# ---------------- ID23 ----------------
# ---------------- ID24 ----------------
# ---------------- ID25 ----------------
# ---------------- ID26 ----------------
# ---------------- ID27 ----------------
# ---------------- ID28 ----------------
# ---------------- ID29 ----------------
# ---------------- ID30 ----------------
# ---------------- ID31 ----------------
# ---------------- ID32 ----------------
# ---------------- ID33 ----------------
# ---------------- ID34 ----------------
bool remote_control_mode
bool remote_heartbeat
# ---------------- ID35 ----------------
# ---------------- ID36 ----------------
float32 spreader_left_extend_mm 
float32 spreader_right_extend_mm 
float32 spreader_side_shift_mm 
float32 mast_tilt_angle_deg
# ---------------- ID37 ----------------
float32 wheel_angle_deg
float32 mast_height_mm

# 状态信息
uint32 active_id
")



(provide :forklift_can/ForkliftStatus "a14a0779d5ac9af6f264b26d5251443d")


