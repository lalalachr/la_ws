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

class ControlCommand {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.horiz = null;
      this.vert = null;
      this.source = null;
    }
    else {
      if (initObj.hasOwnProperty('horiz')) {
        this.horiz = initObj.horiz
      }
      else {
        this.horiz = 0;
      }
      if (initObj.hasOwnProperty('vert')) {
        this.vert = initObj.vert
      }
      else {
        this.vert = 0;
      }
      if (initObj.hasOwnProperty('source')) {
        this.source = initObj.source
      }
      else {
        this.source = '';
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type ControlCommand
    // Serialize message field [horiz]
    bufferOffset = _serializer.int8(obj.horiz, buffer, bufferOffset);
    // Serialize message field [vert]
    bufferOffset = _serializer.int8(obj.vert, buffer, bufferOffset);
    // Serialize message field [source]
    bufferOffset = _serializer.string(obj.source, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type ControlCommand
    let len;
    let data = new ControlCommand(null);
    // Deserialize message field [horiz]
    data.horiz = _deserializer.int8(buffer, bufferOffset);
    // Deserialize message field [vert]
    data.vert = _deserializer.int8(buffer, bufferOffset);
    // Deserialize message field [source]
    data.source = _deserializer.string(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    let length = 0;
    length += _getByteLength(object.source);
    return length + 6;
  }

  static datatype() {
    // Returns string type for a message object
    return 'keyhole_detector/ControlCommand';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'f913e98a85462d181bb999b583e63905';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    # 控制指令（数字量）
    # 水平：-1 向左，0 停止，1 向右
    # 垂直：-1 向下，0 停止，1 向上
    int8 horiz
    int8 vert
    
    # 当前控制来源：auto / keyboard
    string source
    
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new ControlCommand(null);
    if (msg.horiz !== undefined) {
      resolved.horiz = msg.horiz;
    }
    else {
      resolved.horiz = 0
    }

    if (msg.vert !== undefined) {
      resolved.vert = msg.vert;
    }
    else {
      resolved.vert = 0
    }

    if (msg.source !== undefined) {
      resolved.source = msg.source;
    }
    else {
      resolved.source = ''
    }

    return resolved;
    }
};

module.exports = ControlCommand;
