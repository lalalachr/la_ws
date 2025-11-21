; Auto-generated. Do not edit!


(cl:in-package keyhole_detector-msg)


;//! \htmlinclude keyhole_detector.msg.html

(cl:defclass <keyhole_detector> (roslisp-msg-protocol:ros-message)
  ((center_x
    :reader center_x
    :initarg :center_x
    :type cl:float
    :initform 0.0)
   (center_y
    :reader center_y
    :initarg :center_y
    :type cl:float
    :initform 0.0)
   (width
    :reader width
    :initarg :width
    :type cl:float
    :initform 0.0)
   (height
    :reader height
    :initarg :height
    :type cl:float
    :initform 0.0)
   (confidence
    :reader confidence
    :initarg :confidence
    :type cl:float
    :initform 0.0)
   (source_camera
    :reader source_camera
    :initarg :source_camera
    :type cl:string
    :initform ""))
)

(cl:defclass keyhole_detector (<keyhole_detector>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <keyhole_detector>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'keyhole_detector)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name keyhole_detector-msg:<keyhole_detector> is deprecated: use keyhole_detector-msg:keyhole_detector instead.")))

(cl:ensure-generic-function 'center_x-val :lambda-list '(m))
(cl:defmethod center_x-val ((m <keyhole_detector>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:center_x-val is deprecated.  Use keyhole_detector-msg:center_x instead.")
  (center_x m))

(cl:ensure-generic-function 'center_y-val :lambda-list '(m))
(cl:defmethod center_y-val ((m <keyhole_detector>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:center_y-val is deprecated.  Use keyhole_detector-msg:center_y instead.")
  (center_y m))

(cl:ensure-generic-function 'width-val :lambda-list '(m))
(cl:defmethod width-val ((m <keyhole_detector>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:width-val is deprecated.  Use keyhole_detector-msg:width instead.")
  (width m))

(cl:ensure-generic-function 'height-val :lambda-list '(m))
(cl:defmethod height-val ((m <keyhole_detector>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:height-val is deprecated.  Use keyhole_detector-msg:height instead.")
  (height m))

(cl:ensure-generic-function 'confidence-val :lambda-list '(m))
(cl:defmethod confidence-val ((m <keyhole_detector>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:confidence-val is deprecated.  Use keyhole_detector-msg:confidence instead.")
  (confidence m))

(cl:ensure-generic-function 'source_camera-val :lambda-list '(m))
(cl:defmethod source_camera-val ((m <keyhole_detector>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:source_camera-val is deprecated.  Use keyhole_detector-msg:source_camera instead.")
  (source_camera m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <keyhole_detector>) ostream)
  "Serializes a message object of type '<keyhole_detector>"
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'center_x))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'center_y))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'width))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'height))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'confidence))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'source_camera))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'source_camera))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <keyhole_detector>) istream)
  "Deserializes a message object of type '<keyhole_detector>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'center_x) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'center_y) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'width) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'height) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'confidence) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'source_camera) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'source_camera) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<keyhole_detector>)))
  "Returns string type for a message object of type '<keyhole_detector>"
  "keyhole_detector/keyhole_detector")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'keyhole_detector)))
  "Returns string type for a message object of type 'keyhole_detector"
  "keyhole_detector/keyhole_detector")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<keyhole_detector>)))
  "Returns md5sum for a message object of type '<keyhole_detector>"
  "fb7bd7366a9f0798848b1e5c8b399677")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'keyhole_detector)))
  "Returns md5sum for a message object of type 'keyhole_detector"
  "fb7bd7366a9f0798848b1e5c8b399677")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<keyhole_detector>)))
  "Returns full string definition for message of type '<keyhole_detector>"
  (cl:format cl:nil "float32 center_x~%float32 center_y~%float32 width~%float32 height~%float32 confidence~%string source_camera~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'keyhole_detector)))
  "Returns full string definition for message of type 'keyhole_detector"
  (cl:format cl:nil "float32 center_x~%float32 center_y~%float32 width~%float32 height~%float32 confidence~%string source_camera~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <keyhole_detector>))
  (cl:+ 0
     4
     4
     4
     4
     4
     4 (cl:length (cl:slot-value msg 'source_camera))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <keyhole_detector>))
  "Converts a ROS message object to a list"
  (cl:list 'keyhole_detector
    (cl:cons ':center_x (center_x msg))
    (cl:cons ':center_y (center_y msg))
    (cl:cons ':width (width msg))
    (cl:cons ':height (height msg))
    (cl:cons ':confidence (confidence msg))
    (cl:cons ':source_camera (source_camera msg))
))
