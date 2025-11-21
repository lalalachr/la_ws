; Auto-generated. Do not edit!


(cl:in-package forklift_can-msg)


;//! \htmlinclude ForkliftStatus.msg.html

(cl:defclass <ForkliftStatus> (roslisp-msg-protocol:ros-message)
  ((battery_soc
    :reader battery_soc
    :initarg :battery_soc
    :type cl:float
    :initform 0.0)
   (battery_voltage_internal
    :reader battery_voltage_internal
    :initarg :battery_voltage_internal
    :type cl:float
    :initform 0.0)
   (battery_voltage_out
    :reader battery_voltage_out
    :initarg :battery_voltage_out
    :type cl:float
    :initform 0.0)
   (remote_control_mode
    :reader remote_control_mode
    :initarg :remote_control_mode
    :type cl:boolean
    :initform cl:nil)
   (remote_heartbeat
    :reader remote_heartbeat
    :initarg :remote_heartbeat
    :type cl:boolean
    :initform cl:nil)
   (spreader_left_extend_mm
    :reader spreader_left_extend_mm
    :initarg :spreader_left_extend_mm
    :type cl:float
    :initform 0.0)
   (spreader_right_extend_mm
    :reader spreader_right_extend_mm
    :initarg :spreader_right_extend_mm
    :type cl:float
    :initform 0.0)
   (spreader_side_shift_mm
    :reader spreader_side_shift_mm
    :initarg :spreader_side_shift_mm
    :type cl:float
    :initform 0.0)
   (mast_tilt_angle_deg
    :reader mast_tilt_angle_deg
    :initarg :mast_tilt_angle_deg
    :type cl:float
    :initform 0.0)
   (wheel_angle_deg
    :reader wheel_angle_deg
    :initarg :wheel_angle_deg
    :type cl:float
    :initform 0.0)
   (mast_height_mm
    :reader mast_height_mm
    :initarg :mast_height_mm
    :type cl:float
    :initform 0.0)
   (active_id
    :reader active_id
    :initarg :active_id
    :type cl:integer
    :initform 0))
)

(cl:defclass ForkliftStatus (<ForkliftStatus>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <ForkliftStatus>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'ForkliftStatus)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name forklift_can-msg:<ForkliftStatus> is deprecated: use forklift_can-msg:ForkliftStatus instead.")))

(cl:ensure-generic-function 'battery_soc-val :lambda-list '(m))
(cl:defmethod battery_soc-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:battery_soc-val is deprecated.  Use forklift_can-msg:battery_soc instead.")
  (battery_soc m))

(cl:ensure-generic-function 'battery_voltage_internal-val :lambda-list '(m))
(cl:defmethod battery_voltage_internal-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:battery_voltage_internal-val is deprecated.  Use forklift_can-msg:battery_voltage_internal instead.")
  (battery_voltage_internal m))

(cl:ensure-generic-function 'battery_voltage_out-val :lambda-list '(m))
(cl:defmethod battery_voltage_out-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:battery_voltage_out-val is deprecated.  Use forklift_can-msg:battery_voltage_out instead.")
  (battery_voltage_out m))

(cl:ensure-generic-function 'remote_control_mode-val :lambda-list '(m))
(cl:defmethod remote_control_mode-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:remote_control_mode-val is deprecated.  Use forklift_can-msg:remote_control_mode instead.")
  (remote_control_mode m))

(cl:ensure-generic-function 'remote_heartbeat-val :lambda-list '(m))
(cl:defmethod remote_heartbeat-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:remote_heartbeat-val is deprecated.  Use forklift_can-msg:remote_heartbeat instead.")
  (remote_heartbeat m))

(cl:ensure-generic-function 'spreader_left_extend_mm-val :lambda-list '(m))
(cl:defmethod spreader_left_extend_mm-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:spreader_left_extend_mm-val is deprecated.  Use forklift_can-msg:spreader_left_extend_mm instead.")
  (spreader_left_extend_mm m))

(cl:ensure-generic-function 'spreader_right_extend_mm-val :lambda-list '(m))
(cl:defmethod spreader_right_extend_mm-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:spreader_right_extend_mm-val is deprecated.  Use forklift_can-msg:spreader_right_extend_mm instead.")
  (spreader_right_extend_mm m))

(cl:ensure-generic-function 'spreader_side_shift_mm-val :lambda-list '(m))
(cl:defmethod spreader_side_shift_mm-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:spreader_side_shift_mm-val is deprecated.  Use forklift_can-msg:spreader_side_shift_mm instead.")
  (spreader_side_shift_mm m))

(cl:ensure-generic-function 'mast_tilt_angle_deg-val :lambda-list '(m))
(cl:defmethod mast_tilt_angle_deg-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:mast_tilt_angle_deg-val is deprecated.  Use forklift_can-msg:mast_tilt_angle_deg instead.")
  (mast_tilt_angle_deg m))

(cl:ensure-generic-function 'wheel_angle_deg-val :lambda-list '(m))
(cl:defmethod wheel_angle_deg-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:wheel_angle_deg-val is deprecated.  Use forklift_can-msg:wheel_angle_deg instead.")
  (wheel_angle_deg m))

(cl:ensure-generic-function 'mast_height_mm-val :lambda-list '(m))
(cl:defmethod mast_height_mm-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:mast_height_mm-val is deprecated.  Use forklift_can-msg:mast_height_mm instead.")
  (mast_height_mm m))

(cl:ensure-generic-function 'active_id-val :lambda-list '(m))
(cl:defmethod active_id-val ((m <ForkliftStatus>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader forklift_can-msg:active_id-val is deprecated.  Use forklift_can-msg:active_id instead.")
  (active_id m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <ForkliftStatus>) ostream)
  "Serializes a message object of type '<ForkliftStatus>"
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'battery_soc))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'battery_voltage_internal))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'battery_voltage_out))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'remote_control_mode) 1 0)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'remote_heartbeat) 1 0)) ostream)
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'spreader_left_extend_mm))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'spreader_right_extend_mm))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'spreader_side_shift_mm))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'mast_tilt_angle_deg))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'wheel_angle_deg))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'mast_height_mm))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'active_id)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 8) (cl:slot-value msg 'active_id)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 16) (cl:slot-value msg 'active_id)) ostream)
  (cl:write-byte (cl:ldb (cl:byte 8 24) (cl:slot-value msg 'active_id)) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <ForkliftStatus>) istream)
  "Deserializes a message object of type '<ForkliftStatus>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'battery_soc) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'battery_voltage_internal) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'battery_voltage_out) (roslisp-utils:decode-single-float-bits bits)))
    (cl:setf (cl:slot-value msg 'remote_control_mode) (cl:not (cl:zerop (cl:read-byte istream))))
    (cl:setf (cl:slot-value msg 'remote_heartbeat) (cl:not (cl:zerop (cl:read-byte istream))))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'spreader_left_extend_mm) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'spreader_right_extend_mm) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'spreader_side_shift_mm) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'mast_tilt_angle_deg) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'wheel_angle_deg) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'mast_height_mm) (roslisp-utils:decode-single-float-bits bits)))
    (cl:setf (cl:ldb (cl:byte 8 0) (cl:slot-value msg 'active_id)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 8) (cl:slot-value msg 'active_id)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 16) (cl:slot-value msg 'active_id)) (cl:read-byte istream))
    (cl:setf (cl:ldb (cl:byte 8 24) (cl:slot-value msg 'active_id)) (cl:read-byte istream))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<ForkliftStatus>)))
  "Returns string type for a message object of type '<ForkliftStatus>"
  "forklift_can/ForkliftStatus")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'ForkliftStatus)))
  "Returns string type for a message object of type 'ForkliftStatus"
  "forklift_can/ForkliftStatus")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<ForkliftStatus>)))
  "Returns md5sum for a message object of type '<ForkliftStatus>"
  "a14a0779d5ac9af6f264b26d5251443d")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'ForkliftStatus)))
  "Returns md5sum for a message object of type 'ForkliftStatus"
  "a14a0779d5ac9af6f264b26d5251443d")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<ForkliftStatus>)))
  "Returns full string definition for message of type '<ForkliftStatus>"
  (cl:format cl:nil "# ---------------- ID10 ----------------~%float32 battery_soc~%float32 battery_voltage_internal~%float32 battery_voltage_out~%# ---------------- ID11 ----------------~%# ---------------- ID12 ----------------~%# ---------------- ID13 ----------------~%# ---------------- ID14 ----------------~%# ---------------- ID15 ----------------~%# ---------------- ID16 ----------------~%# ---------------- ID17 ----------------~%# ---------------- ID18 ----------------~%# ---------------- ID19 ----------------~%# ---------------- ID20 ----------------~%# ---------------- ID21 ----------------~%# ---------------- ID22 ----------------~%# ---------------- ID23 ----------------~%# ---------------- ID24 ----------------~%# ---------------- ID25 ----------------~%# ---------------- ID26 ----------------~%# ---------------- ID27 ----------------~%# ---------------- ID28 ----------------~%# ---------------- ID29 ----------------~%# ---------------- ID30 ----------------~%# ---------------- ID31 ----------------~%# ---------------- ID32 ----------------~%# ---------------- ID33 ----------------~%# ---------------- ID34 ----------------~%bool remote_control_mode~%bool remote_heartbeat~%# ---------------- ID35 ----------------~%# ---------------- ID36 ----------------~%float32 spreader_left_extend_mm ~%float32 spreader_right_extend_mm ~%float32 spreader_side_shift_mm ~%float32 mast_tilt_angle_deg~%# ---------------- ID37 ----------------~%float32 wheel_angle_deg~%float32 mast_height_mm~%~%# 状态信息~%uint32 active_id~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'ForkliftStatus)))
  "Returns full string definition for message of type 'ForkliftStatus"
  (cl:format cl:nil "# ---------------- ID10 ----------------~%float32 battery_soc~%float32 battery_voltage_internal~%float32 battery_voltage_out~%# ---------------- ID11 ----------------~%# ---------------- ID12 ----------------~%# ---------------- ID13 ----------------~%# ---------------- ID14 ----------------~%# ---------------- ID15 ----------------~%# ---------------- ID16 ----------------~%# ---------------- ID17 ----------------~%# ---------------- ID18 ----------------~%# ---------------- ID19 ----------------~%# ---------------- ID20 ----------------~%# ---------------- ID21 ----------------~%# ---------------- ID22 ----------------~%# ---------------- ID23 ----------------~%# ---------------- ID24 ----------------~%# ---------------- ID25 ----------------~%# ---------------- ID26 ----------------~%# ---------------- ID27 ----------------~%# ---------------- ID28 ----------------~%# ---------------- ID29 ----------------~%# ---------------- ID30 ----------------~%# ---------------- ID31 ----------------~%# ---------------- ID32 ----------------~%# ---------------- ID33 ----------------~%# ---------------- ID34 ----------------~%bool remote_control_mode~%bool remote_heartbeat~%# ---------------- ID35 ----------------~%# ---------------- ID36 ----------------~%float32 spreader_left_extend_mm ~%float32 spreader_right_extend_mm ~%float32 spreader_side_shift_mm ~%float32 mast_tilt_angle_deg~%# ---------------- ID37 ----------------~%float32 wheel_angle_deg~%float32 mast_height_mm~%~%# 状态信息~%uint32 active_id~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <ForkliftStatus>))
  (cl:+ 0
     4
     4
     4
     1
     1
     4
     4
     4
     4
     4
     4
     4
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <ForkliftStatus>))
  "Converts a ROS message object to a list"
  (cl:list 'ForkliftStatus
    (cl:cons ':battery_soc (battery_soc msg))
    (cl:cons ':battery_voltage_internal (battery_voltage_internal msg))
    (cl:cons ':battery_voltage_out (battery_voltage_out msg))
    (cl:cons ':remote_control_mode (remote_control_mode msg))
    (cl:cons ':remote_heartbeat (remote_heartbeat msg))
    (cl:cons ':spreader_left_extend_mm (spreader_left_extend_mm msg))
    (cl:cons ':spreader_right_extend_mm (spreader_right_extend_mm msg))
    (cl:cons ':spreader_side_shift_mm (spreader_side_shift_mm msg))
    (cl:cons ':mast_tilt_angle_deg (mast_tilt_angle_deg msg))
    (cl:cons ':wheel_angle_deg (wheel_angle_deg msg))
    (cl:cons ':mast_height_mm (mast_height_mm msg))
    (cl:cons ':active_id (active_id msg))
))
