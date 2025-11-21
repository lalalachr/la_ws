; Auto-generated. Do not edit!


(cl:in-package keyhole_detector-msg)


;//! \htmlinclude KeyholePairResult.msg.html

(cl:defclass <KeyholePairResult> (roslisp-msg-protocol:ros-message)
  ((keyhole_cx
    :reader keyhole_cx
    :initarg :keyhole_cx
    :type cl:float
    :initform 0.0)
   (keyhole_cy
    :reader keyhole_cy
    :initarg :keyhole_cy
    :type cl:float
    :initform 0.0)
   (keyhole_w
    :reader keyhole_w
    :initarg :keyhole_w
    :type cl:float
    :initform 0.0)
   (keyhole_h
    :reader keyhole_h
    :initarg :keyhole_h
    :type cl:float
    :initform 0.0)
   (keyhole_conf
    :reader keyhole_conf
    :initarg :keyhole_conf
    :type cl:float
    :initform 0.0)
   (lock_cx
    :reader lock_cx
    :initarg :lock_cx
    :type cl:float
    :initform 0.0)
   (lock_cy
    :reader lock_cy
    :initarg :lock_cy
    :type cl:float
    :initform 0.0)
   (lock_w
    :reader lock_w
    :initarg :lock_w
    :type cl:float
    :initform 0.0)
   (lock_h
    :reader lock_h
    :initarg :lock_h
    :type cl:float
    :initform 0.0)
   (lock_conf
    :reader lock_conf
    :initarg :lock_conf
    :type cl:float
    :initform 0.0)
   (lockfoot_cx
    :reader lockfoot_cx
    :initarg :lockfoot_cx
    :type cl:float
    :initform 0.0)
   (lockfoot_cy
    :reader lockfoot_cy
    :initarg :lockfoot_cy
    :type cl:float
    :initform 0.0)
   (lockfoot_w
    :reader lockfoot_w
    :initarg :lockfoot_w
    :type cl:float
    :initform 0.0)
   (lockfoot_h
    :reader lockfoot_h
    :initarg :lockfoot_h
    :type cl:float
    :initform 0.0)
   (lockfoot_score
    :reader lockfoot_score
    :initarg :lockfoot_score
    :type cl:float
    :initform 0.0)
   (dx_pixels
    :reader dx_pixels
    :initarg :dx_pixels
    :type cl:float
    :initform 0.0)
   (dy_pixels
    :reader dy_pixels
    :initarg :dy_pixels
    :type cl:float
    :initform 0.0)
   (source_mode
    :reader source_mode
    :initarg :source_mode
    :type cl:string
    :initform ""))
)

(cl:defclass KeyholePairResult (<KeyholePairResult>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <KeyholePairResult>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'KeyholePairResult)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name keyhole_detector-msg:<KeyholePairResult> is deprecated: use keyhole_detector-msg:KeyholePairResult instead.")))

(cl:ensure-generic-function 'keyhole_cx-val :lambda-list '(m))
(cl:defmethod keyhole_cx-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:keyhole_cx-val is deprecated.  Use keyhole_detector-msg:keyhole_cx instead.")
  (keyhole_cx m))

(cl:ensure-generic-function 'keyhole_cy-val :lambda-list '(m))
(cl:defmethod keyhole_cy-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:keyhole_cy-val is deprecated.  Use keyhole_detector-msg:keyhole_cy instead.")
  (keyhole_cy m))

(cl:ensure-generic-function 'keyhole_w-val :lambda-list '(m))
(cl:defmethod keyhole_w-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:keyhole_w-val is deprecated.  Use keyhole_detector-msg:keyhole_w instead.")
  (keyhole_w m))

(cl:ensure-generic-function 'keyhole_h-val :lambda-list '(m))
(cl:defmethod keyhole_h-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:keyhole_h-val is deprecated.  Use keyhole_detector-msg:keyhole_h instead.")
  (keyhole_h m))

(cl:ensure-generic-function 'keyhole_conf-val :lambda-list '(m))
(cl:defmethod keyhole_conf-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:keyhole_conf-val is deprecated.  Use keyhole_detector-msg:keyhole_conf instead.")
  (keyhole_conf m))

(cl:ensure-generic-function 'lock_cx-val :lambda-list '(m))
(cl:defmethod lock_cx-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lock_cx-val is deprecated.  Use keyhole_detector-msg:lock_cx instead.")
  (lock_cx m))

(cl:ensure-generic-function 'lock_cy-val :lambda-list '(m))
(cl:defmethod lock_cy-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lock_cy-val is deprecated.  Use keyhole_detector-msg:lock_cy instead.")
  (lock_cy m))

(cl:ensure-generic-function 'lock_w-val :lambda-list '(m))
(cl:defmethod lock_w-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lock_w-val is deprecated.  Use keyhole_detector-msg:lock_w instead.")
  (lock_w m))

(cl:ensure-generic-function 'lock_h-val :lambda-list '(m))
(cl:defmethod lock_h-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lock_h-val is deprecated.  Use keyhole_detector-msg:lock_h instead.")
  (lock_h m))

(cl:ensure-generic-function 'lock_conf-val :lambda-list '(m))
(cl:defmethod lock_conf-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lock_conf-val is deprecated.  Use keyhole_detector-msg:lock_conf instead.")
  (lock_conf m))

(cl:ensure-generic-function 'lockfoot_cx-val :lambda-list '(m))
(cl:defmethod lockfoot_cx-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lockfoot_cx-val is deprecated.  Use keyhole_detector-msg:lockfoot_cx instead.")
  (lockfoot_cx m))

(cl:ensure-generic-function 'lockfoot_cy-val :lambda-list '(m))
(cl:defmethod lockfoot_cy-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lockfoot_cy-val is deprecated.  Use keyhole_detector-msg:lockfoot_cy instead.")
  (lockfoot_cy m))

(cl:ensure-generic-function 'lockfoot_w-val :lambda-list '(m))
(cl:defmethod lockfoot_w-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lockfoot_w-val is deprecated.  Use keyhole_detector-msg:lockfoot_w instead.")
  (lockfoot_w m))

(cl:ensure-generic-function 'lockfoot_h-val :lambda-list '(m))
(cl:defmethod lockfoot_h-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lockfoot_h-val is deprecated.  Use keyhole_detector-msg:lockfoot_h instead.")
  (lockfoot_h m))

(cl:ensure-generic-function 'lockfoot_score-val :lambda-list '(m))
(cl:defmethod lockfoot_score-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:lockfoot_score-val is deprecated.  Use keyhole_detector-msg:lockfoot_score instead.")
  (lockfoot_score m))

(cl:ensure-generic-function 'dx_pixels-val :lambda-list '(m))
(cl:defmethod dx_pixels-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:dx_pixels-val is deprecated.  Use keyhole_detector-msg:dx_pixels instead.")
  (dx_pixels m))

(cl:ensure-generic-function 'dy_pixels-val :lambda-list '(m))
(cl:defmethod dy_pixels-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:dy_pixels-val is deprecated.  Use keyhole_detector-msg:dy_pixels instead.")
  (dy_pixels m))

(cl:ensure-generic-function 'source_mode-val :lambda-list '(m))
(cl:defmethod source_mode-val ((m <KeyholePairResult>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader keyhole_detector-msg:source_mode-val is deprecated.  Use keyhole_detector-msg:source_mode instead.")
  (source_mode m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <KeyholePairResult>) ostream)
  "Serializes a message object of type '<KeyholePairResult>"
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'keyhole_cx))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'keyhole_cy))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'keyhole_w))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'keyhole_h))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'keyhole_conf))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lock_cx))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lock_cy))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lock_w))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lock_h))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lock_conf))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lockfoot_cx))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lockfoot_cy))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lockfoot_w))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lockfoot_h))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'lockfoot_score))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'dx_pixels))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'dy_pixels))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:let ((__ros_str_len (cl:length (cl:slot-value msg 'source_mode))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) __ros_str_len) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) __ros_str_len) ostream))
  (cl:map cl:nil #'(cl:lambda (c) (cl:write-byte (cl:char-code c) ostream)) (cl:slot-value msg 'source_mode))
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <KeyholePairResult>) istream)
  "Deserializes a message object of type '<KeyholePairResult>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'keyhole_cx) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'keyhole_cy) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'keyhole_w) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'keyhole_h) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'keyhole_conf) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lock_cx) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lock_cy) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lock_w) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lock_h) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lock_conf) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lockfoot_cx) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lockfoot_cy) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lockfoot_w) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lockfoot_h) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'lockfoot_score) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'dx_pixels) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'dy_pixels) (roslisp-utils:decode-single-float-bits bits)))
    (cl:let ((__ros_str_len 0))
      (cl:setf (cl:ldb (cl:byte 8 0) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) __ros_str_len) (cl:read-byte istream))
      (cl:setf (cl:slot-value msg 'source_mode) (cl:make-string __ros_str_len))
      (cl:dotimes (__ros_str_idx __ros_str_len msg)
        (cl:setf (cl:char (cl:slot-value msg 'source_mode) __ros_str_idx) (cl:code-char (cl:read-byte istream)))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<KeyholePairResult>)))
  "Returns string type for a message object of type '<KeyholePairResult>"
  "keyhole_detector/KeyholePairResult")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'KeyholePairResult)))
  "Returns string type for a message object of type 'KeyholePairResult"
  "keyhole_detector/KeyholePairResult")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<KeyholePairResult>)))
  "Returns md5sum for a message object of type '<KeyholePairResult>"
  "7b76ca3bbbca161f6b4f02413714db01")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'KeyholePairResult)))
  "Returns md5sum for a message object of type 'KeyholePairResult"
  "7b76ca3bbbca161f6b4f02413714db01")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<KeyholePairResult>)))
  "Returns full string definition for message of type '<KeyholePairResult>"
  (cl:format cl:nil "# ----------------------------~%# Keyhole 检测信息~%# ----------------------------~%float32 keyhole_cx~%float32 keyhole_cy~%float32 keyhole_w~%float32 keyhole_h~%float32 keyhole_conf~%~%# ----------------------------~%# Lock (吊具锁) 检测信息~%# ----------------------------~%float32 lock_cx~%float32 lock_cy~%float32 lock_w~%float32 lock_h~%float32 lock_conf~%~%# ----------------------------~%# 旧锁脚 (lockfoot) 信息 (可选保留，兼容之前的节点)~%# ----------------------------~%float32 lockfoot_cx~%float32 lockfoot_cy~%float32 lockfoot_w~%float32 lockfoot_h~%float32 lockfoot_score~%~%# ----------------------------~%# 两中心点的水平距离（像素）~%# ----------------------------~%float32 dx_pixels~%float32 dy_pixels   # Y轴差（新增）~%~%# ----------------------------~%# 来源信息（模式或相机）~%# ----------------------------~%string source_mode~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'KeyholePairResult)))
  "Returns full string definition for message of type 'KeyholePairResult"
  (cl:format cl:nil "# ----------------------------~%# Keyhole 检测信息~%# ----------------------------~%float32 keyhole_cx~%float32 keyhole_cy~%float32 keyhole_w~%float32 keyhole_h~%float32 keyhole_conf~%~%# ----------------------------~%# Lock (吊具锁) 检测信息~%# ----------------------------~%float32 lock_cx~%float32 lock_cy~%float32 lock_w~%float32 lock_h~%float32 lock_conf~%~%# ----------------------------~%# 旧锁脚 (lockfoot) 信息 (可选保留，兼容之前的节点)~%# ----------------------------~%float32 lockfoot_cx~%float32 lockfoot_cy~%float32 lockfoot_w~%float32 lockfoot_h~%float32 lockfoot_score~%~%# ----------------------------~%# 两中心点的水平距离（像素）~%# ----------------------------~%float32 dx_pixels~%float32 dy_pixels   # Y轴差（新增）~%~%# ----------------------------~%# 来源信息（模式或相机）~%# ----------------------------~%string source_mode~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <KeyholePairResult>))
  (cl:+ 0
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4
     4 (cl:length (cl:slot-value msg 'source_mode))
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <KeyholePairResult>))
  "Converts a ROS message object to a list"
  (cl:list 'KeyholePairResult
    (cl:cons ':keyhole_cx (keyhole_cx msg))
    (cl:cons ':keyhole_cy (keyhole_cy msg))
    (cl:cons ':keyhole_w (keyhole_w msg))
    (cl:cons ':keyhole_h (keyhole_h msg))
    (cl:cons ':keyhole_conf (keyhole_conf msg))
    (cl:cons ':lock_cx (lock_cx msg))
    (cl:cons ':lock_cy (lock_cy msg))
    (cl:cons ':lock_w (lock_w msg))
    (cl:cons ':lock_h (lock_h msg))
    (cl:cons ':lock_conf (lock_conf msg))
    (cl:cons ':lockfoot_cx (lockfoot_cx msg))
    (cl:cons ':lockfoot_cy (lockfoot_cy msg))
    (cl:cons ':lockfoot_w (lockfoot_w msg))
    (cl:cons ':lockfoot_h (lockfoot_h msg))
    (cl:cons ':lockfoot_score (lockfoot_score msg))
    (cl:cons ':dx_pixels (dx_pixels msg))
    (cl:cons ':dy_pixels (dy_pixels msg))
    (cl:cons ':source_mode (source_mode msg))
))
