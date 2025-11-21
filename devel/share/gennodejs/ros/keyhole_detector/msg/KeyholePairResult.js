// Auto-generated. Do not edit!

// (in-package keyhole_detector.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------

class KeyholePairResult {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.keyhole_cx = null;
      this.keyhole_cy = null;
      this.keyhole_w = null;
      this.keyhole_h = null;
      this.keyhole_conf = null;
      this.lock_cx = null;
      this.lock_cy = null;
      this.lock_w = null;
      this.lock_h = null;
      this.lock_conf = null;
      this.lockfoot_cx = null;
      this.lockfoot_cy = null;
      this.lockfoot_w = null;
      this.lockfoot_h = null;
      this.lockfoot_score = null;
      this.dx_pixels = null;
      this.dy_pixels = null;
      this.source_mode = null;
    }
    else {
      if (initObj.hasOwnProperty('keyhole_cx')) {
        this.keyhole_cx = initObj.keyhole_cx
      }
      else {
        this.keyhole_cx = 0.0;
      }
      if (initObj.hasOwnProperty('keyhole_cy')) {
        this.keyhole_cy = initObj.keyhole_cy
      }
      else {
        this.keyhole_cy = 0.0;
      }
      if (initObj.hasOwnProperty('keyhole_w')) {
        this.keyhole_w = initObj.keyhole_w
      }
      else {
        this.keyhole_w = 0.0;
      }
      if (initObj.hasOwnProperty('keyhole_h')) {
        this.keyhole_h = initObj.keyhole_h
      }
      else {
        this.keyhole_h = 0.0;
      }
      if (initObj.hasOwnProperty('keyhole_conf')) {
        this.keyhole_conf = initObj.keyhole_conf
      }
      else {
        this.keyhole_conf = 0.0;
      }
      if (initObj.hasOwnProperty('lock_cx')) {
        this.lock_cx = initObj.lock_cx
      }
      else {
        this.lock_cx = 0.0;
      }
      if (initObj.hasOwnProperty('lock_cy')) {
        this.lock_cy = initObj.lock_cy
      }
      else {
        this.lock_cy = 0.0;
      }
      if (initObj.hasOwnProperty('lock_w')) {
        this.lock_w = initObj.lock_w
      }
      else {
        this.lock_w = 0.0;
      }
      if (initObj.hasOwnProperty('lock_h')) {
        this.lock_h = initObj.lock_h
      }
      else {
        this.lock_h = 0.0;
      }
      if (initObj.hasOwnProperty('lock_conf')) {
        this.lock_conf = initObj.lock_conf
      }
      else {
        this.lock_conf = 0.0;
      }
      if (initObj.hasOwnProperty('lockfoot_cx')) {
        this.lockfoot_cx = initObj.lockfoot_cx
      }
      else {
        this.lockfoot_cx = 0.0;
      }
      if (initObj.hasOwnProperty('lockfoot_cy')) {
        this.lockfoot_cy = initObj.lockfoot_cy
      }
      else {
        this.lockfoot_cy = 0.0;
      }
      if (initObj.hasOwnProperty('lockfoot_w')) {
        this.lockfoot_w = initObj.lockfoot_w
      }
      else {
        this.lockfoot_w = 0.0;
      }
      if (initObj.hasOwnProperty('lockfoot_h')) {
        this.lockfoot_h = initObj.lockfoot_h
      }
      else {
        this.lockfoot_h = 0.0;
      }
      if (initObj.hasOwnProperty('lockfoot_score')) {
        this.lockfoot_score = initObj.lockfoot_score
      }
      else {
        this.lockfoot_score = 0.0;
      }
      if (initObj.hasOwnProperty('dx_pixels')) {
        this.dx_pixels = initObj.dx_pixels
      }
      else {
        this.dx_pixels = 0.0;
      }
      if (initObj.hasOwnProperty('dy_pixels')) {
        this.dy_pixels = initObj.dy_pixels
      }
      else {
        this.dy_pixels = 0.0;
      }
      if (initObj.hasOwnProperty('source_mode')) {
        this.source_mode = initObj.source_mode
      }
      else {
        this.source_mode = '';
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type KeyholePairResult
    // Serialize message field [keyhole_cx]
    bufferOffset = _serializer.float32(obj.keyhole_cx, buffer, bufferOffset);
    // Serialize message field [keyhole_cy]
    bufferOffset = _serializer.float32(obj.keyhole_cy, buffer, bufferOffset);
    // Serialize message field [keyhole_w]
    bufferOffset = _serializer.float32(obj.keyhole_w, buffer, bufferOffset);
    // Serialize message field [keyhole_h]
    bufferOffset = _serializer.float32(obj.keyhole_h, buffer, bufferOffset);
    // Serialize message field [keyhole_conf]
    bufferOffset = _serializer.float32(obj.keyhole_conf, buffer, bufferOffset);
    // Serialize message field [lock_cx]
    bufferOffset = _serializer.float32(obj.lock_cx, buffer, bufferOffset);
    // Serialize message field [lock_cy]
    bufferOffset = _serializer.float32(obj.lock_cy, buffer, bufferOffset);
    // Serialize message field [lock_w]
    bufferOffset = _serializer.float32(obj.lock_w, buffer, bufferOffset);
    // Serialize message field [lock_h]
    bufferOffset = _serializer.float32(obj.lock_h, buffer, bufferOffset);
    // Serialize message field [lock_conf]
    bufferOffset = _serializer.float32(obj.lock_conf, buffer, bufferOffset);
    // Serialize message field [lockfoot_cx]
    bufferOffset = _serializer.float32(obj.lockfoot_cx, buffer, bufferOffset);
    // Serialize message field [lockfoot_cy]
    bufferOffset = _serializer.float32(obj.lockfoot_cy, buffer, bufferOffset);
    // Serialize message field [lockfoot_w]
    bufferOffset = _serializer.float32(obj.lockfoot_w, buffer, bufferOffset);
    // Serialize message field [lockfoot_h]
    bufferOffset = _serializer.float32(obj.lockfoot_h, buffer, bufferOffset);
    // Serialize message field [lockfoot_score]
    bufferOffset = _serializer.float32(obj.lockfoot_score, buffer, bufferOffset);
    // Serialize message field [dx_pixels]
    bufferOffset = _serializer.float32(obj.dx_pixels, buffer, bufferOffset);
    // Serialize message field [dy_pixels]
    bufferOffset = _serializer.float32(obj.dy_pixels, buffer, bufferOffset);
    // Serialize message field [source_mode]
    bufferOffset = _serializer.string(obj.source_mode, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type KeyholePairResult
    let len;
    let data = new KeyholePairResult(null);
    // Deserialize message field [keyhole_cx]
    data.keyhole_cx = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [keyhole_cy]
    data.keyhole_cy = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [keyhole_w]
    data.keyhole_w = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [keyhole_h]
    data.keyhole_h = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [keyhole_conf]
    data.keyhole_conf = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lock_cx]
    data.lock_cx = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lock_cy]
    data.lock_cy = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lock_w]
    data.lock_w = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lock_h]
    data.lock_h = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lock_conf]
    data.lock_conf = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lockfoot_cx]
    data.lockfoot_cx = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lockfoot_cy]
    data.lockfoot_cy = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lockfoot_w]
    data.lockfoot_w = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lockfoot_h]
    data.lockfoot_h = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [lockfoot_score]
    data.lockfoot_score = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [dx_pixels]
    data.dx_pixels = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [dy_pixels]
    data.dy_pixels = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [source_mode]
    data.source_mode = _deserializer.string(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += _getByteLength(object.source_mode);
    return length + 72;
  }

  static datatype() {
    // Returns string type for a message object
    return 'keyhole_detector/KeyholePairResult';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return '7b76ca3bbbca161f6b4f02413714db01';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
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
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new KeyholePairResult(null);
    if (msg.keyhole_cx !== undefined) {
      resolved.keyhole_cx = msg.keyhole_cx;
    }
    else {
      resolved.keyhole_cx = 0.0
    }

    if (msg.keyhole_cy !== undefined) {
      resolved.keyhole_cy = msg.keyhole_cy;
    }
    else {
      resolved.keyhole_cy = 0.0
    }

    if (msg.keyhole_w !== undefined) {
      resolved.keyhole_w = msg.keyhole_w;
    }
    else {
      resolved.keyhole_w = 0.0
    }

    if (msg.keyhole_h !== undefined) {
      resolved.keyhole_h = msg.keyhole_h;
    }
    else {
      resolved.keyhole_h = 0.0
    }

    if (msg.keyhole_conf !== undefined) {
      resolved.keyhole_conf = msg.keyhole_conf;
    }
    else {
      resolved.keyhole_conf = 0.0
    }

    if (msg.lock_cx !== undefined) {
      resolved.lock_cx = msg.lock_cx;
    }
    else {
      resolved.lock_cx = 0.0
    }

    if (msg.lock_cy !== undefined) {
      resolved.lock_cy = msg.lock_cy;
    }
    else {
      resolved.lock_cy = 0.0
    }

    if (msg.lock_w !== undefined) {
      resolved.lock_w = msg.lock_w;
    }
    else {
      resolved.lock_w = 0.0
    }

    if (msg.lock_h !== undefined) {
      resolved.lock_h = msg.lock_h;
    }
    else {
      resolved.lock_h = 0.0
    }

    if (msg.lock_conf !== undefined) {
      resolved.lock_conf = msg.lock_conf;
    }
    else {
      resolved.lock_conf = 0.0
    }

    if (msg.lockfoot_cx !== undefined) {
      resolved.lockfoot_cx = msg.lockfoot_cx;
    }
    else {
      resolved.lockfoot_cx = 0.0
    }

    if (msg.lockfoot_cy !== undefined) {
      resolved.lockfoot_cy = msg.lockfoot_cy;
    }
    else {
      resolved.lockfoot_cy = 0.0
    }

    if (msg.lockfoot_w !== undefined) {
      resolved.lockfoot_w = msg.lockfoot_w;
    }
    else {
      resolved.lockfoot_w = 0.0
    }

    if (msg.lockfoot_h !== undefined) {
      resolved.lockfoot_h = msg.lockfoot_h;
    }
    else {
      resolved.lockfoot_h = 0.0
    }

    if (msg.lockfoot_score !== undefined) {
      resolved.lockfoot_score = msg.lockfoot_score;
    }
    else {
      resolved.lockfoot_score = 0.0
    }

    if (msg.dx_pixels !== undefined) {
      resolved.dx_pixels = msg.dx_pixels;
    }
    else {
      resolved.dx_pixels = 0.0
    }

    if (msg.dy_pixels !== undefined) {
      resolved.dy_pixels = msg.dy_pixels;
    }
    else {
      resolved.dy_pixels = 0.0
    }

    if (msg.source_mode !== undefined) {
      resolved.source_mode = msg.source_mode;
    }
    else {
      resolved.source_mode = ''
    }

    return resolved;
    }
};

module.exports = KeyholePairResult;
