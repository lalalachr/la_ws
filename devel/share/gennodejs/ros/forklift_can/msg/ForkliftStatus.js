// Auto-generated. Do not edit!

// (in-package forklift_can.msg)


"use strict";

const _serializer = _ros_msg_utils.Serialize;
const _arraySerializer = _serializer.Array;
const _deserializer = _ros_msg_utils.Deserialize;
const _arrayDeserializer = _deserializer.Array;
const _finder = _ros_msg_utils.Find;
const _getByteLength = _ros_msg_utils.getByteLength;

//-----------------------------------------------------------

class ForkliftStatus {
  constructor(initObj={}) {
    if (initObj === null) {
      // initObj === null is a special case for deserialization where we don't initialize fields
      this.battery_soc = null;
      this.battery_voltage_internal = null;
      this.battery_voltage_out = null;
      this.remote_control_mode = null;
      this.remote_heartbeat = null;
      this.spreader_left_extend_mm = null;
      this.spreader_right_extend_mm = null;
      this.spreader_side_shift_mm = null;
      this.mast_tilt_angle_deg = null;
      this.wheel_angle_deg = null;
      this.mast_height_mm = null;
      this.active_id = null;
    }
    else {
      if (initObj.hasOwnProperty('battery_soc')) {
        this.battery_soc = initObj.battery_soc
      }
      else {
        this.battery_soc = 0.0;
      }
      if (initObj.hasOwnProperty('battery_voltage_internal')) {
        this.battery_voltage_internal = initObj.battery_voltage_internal
      }
      else {
        this.battery_voltage_internal = 0.0;
      }
      if (initObj.hasOwnProperty('battery_voltage_out')) {
        this.battery_voltage_out = initObj.battery_voltage_out
      }
      else {
        this.battery_voltage_out = 0.0;
      }
      if (initObj.hasOwnProperty('remote_control_mode')) {
        this.remote_control_mode = initObj.remote_control_mode
      }
      else {
        this.remote_control_mode = false;
      }
      if (initObj.hasOwnProperty('remote_heartbeat')) {
        this.remote_heartbeat = initObj.remote_heartbeat
      }
      else {
        this.remote_heartbeat = false;
      }
      if (initObj.hasOwnProperty('spreader_left_extend_mm')) {
        this.spreader_left_extend_mm = initObj.spreader_left_extend_mm
      }
      else {
        this.spreader_left_extend_mm = 0.0;
      }
      if (initObj.hasOwnProperty('spreader_right_extend_mm')) {
        this.spreader_right_extend_mm = initObj.spreader_right_extend_mm
      }
      else {
        this.spreader_right_extend_mm = 0.0;
      }
      if (initObj.hasOwnProperty('spreader_side_shift_mm')) {
        this.spreader_side_shift_mm = initObj.spreader_side_shift_mm
      }
      else {
        this.spreader_side_shift_mm = 0.0;
      }
      if (initObj.hasOwnProperty('mast_tilt_angle_deg')) {
        this.mast_tilt_angle_deg = initObj.mast_tilt_angle_deg
      }
      else {
        this.mast_tilt_angle_deg = 0.0;
      }
      if (initObj.hasOwnProperty('wheel_angle_deg')) {
        this.wheel_angle_deg = initObj.wheel_angle_deg
      }
      else {
        this.wheel_angle_deg = 0.0;
      }
      if (initObj.hasOwnProperty('mast_height_mm')) {
        this.mast_height_mm = initObj.mast_height_mm
      }
      else {
        this.mast_height_mm = 0.0;
      }
      if (initObj.hasOwnProperty('active_id')) {
        this.active_id = initObj.active_id
      }
      else {
        this.active_id = 0;
      }
    }
  }

  static serialize(obj, buffer, bufferOffset) {
    // Serializes a message object of type ForkliftStatus
    // Serialize message field [battery_soc]
    bufferOffset = _serializer.float32(obj.battery_soc, buffer, bufferOffset);
    // Serialize message field [battery_voltage_internal]
    bufferOffset = _serializer.float32(obj.battery_voltage_internal, buffer, bufferOffset);
    // Serialize message field [battery_voltage_out]
    bufferOffset = _serializer.float32(obj.battery_voltage_out, buffer, bufferOffset);
    // Serialize message field [remote_control_mode]
    bufferOffset = _serializer.bool(obj.remote_control_mode, buffer, bufferOffset);
    // Serialize message field [remote_heartbeat]
    bufferOffset = _serializer.bool(obj.remote_heartbeat, buffer, bufferOffset);
    // Serialize message field [spreader_left_extend_mm]
    bufferOffset = _serializer.float32(obj.spreader_left_extend_mm, buffer, bufferOffset);
    // Serialize message field [spreader_right_extend_mm]
    bufferOffset = _serializer.float32(obj.spreader_right_extend_mm, buffer, bufferOffset);
    // Serialize message field [spreader_side_shift_mm]
    bufferOffset = _serializer.float32(obj.spreader_side_shift_mm, buffer, bufferOffset);
    // Serialize message field [mast_tilt_angle_deg]
    bufferOffset = _serializer.float32(obj.mast_tilt_angle_deg, buffer, bufferOffset);
    // Serialize message field [wheel_angle_deg]
    bufferOffset = _serializer.float32(obj.wheel_angle_deg, buffer, bufferOffset);
    // Serialize message field [mast_height_mm]
    bufferOffset = _serializer.float32(obj.mast_height_mm, buffer, bufferOffset);
    // Serialize message field [active_id]
    bufferOffset = _serializer.uint32(obj.active_id, buffer, bufferOffset);
    return bufferOffset;
  }

  static deserialize(buffer, bufferOffset=[0]) {
    //deserializes a message object of type ForkliftStatus
    let len;
    let data = new ForkliftStatus(null);
    // Deserialize message field [battery_soc]
    data.battery_soc = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [battery_voltage_internal]
    data.battery_voltage_internal = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [battery_voltage_out]
    data.battery_voltage_out = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [remote_control_mode]
    data.remote_control_mode = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [remote_heartbeat]
    data.remote_heartbeat = _deserializer.bool(buffer, bufferOffset);
    // Deserialize message field [spreader_left_extend_mm]
    data.spreader_left_extend_mm = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [spreader_right_extend_mm]
    data.spreader_right_extend_mm = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [spreader_side_shift_mm]
    data.spreader_side_shift_mm = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [mast_tilt_angle_deg]
    data.mast_tilt_angle_deg = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [wheel_angle_deg]
    data.wheel_angle_deg = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [mast_height_mm]
    data.mast_height_mm = _deserializer.float32(buffer, bufferOffset);
    // Deserialize message field [active_id]
    data.active_id = _deserializer.uint32(buffer, bufferOffset);
    return data;
  }

  static getMessageSize(object) {
    return 42;
  }

  static datatype() {
    // Returns string type for a message object
    return 'forklift_can/ForkliftStatus';
  }

  static md5sum() {
    //Returns md5sum for a message object
    return 'a14a0779d5ac9af6f264b26d5251443d';
  }

  static messageDefinition() {
    // Returns full string definition for message
    return `
    # ---------------- ID10 ----------------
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
    `;
  }

  static Resolve(msg) {
    // deep-construct a valid message object instance of whatever was passed in
    if (typeof msg !== 'object' || msg === null) {
      msg = {};
    }
    const resolved = new ForkliftStatus(null);
    if (msg.battery_soc !== undefined) {
      resolved.battery_soc = msg.battery_soc;
    }
    else {
      resolved.battery_soc = 0.0
    }

    if (msg.battery_voltage_internal !== undefined) {
      resolved.battery_voltage_internal = msg.battery_voltage_internal;
    }
    else {
      resolved.battery_voltage_internal = 0.0
    }

    if (msg.battery_voltage_out !== undefined) {
      resolved.battery_voltage_out = msg.battery_voltage_out;
    }
    else {
      resolved.battery_voltage_out = 0.0
    }

    if (msg.remote_control_mode !== undefined) {
      resolved.remote_control_mode = msg.remote_control_mode;
    }
    else {
      resolved.remote_control_mode = false
    }

    if (msg.remote_heartbeat !== undefined) {
      resolved.remote_heartbeat = msg.remote_heartbeat;
    }
    else {
      resolved.remote_heartbeat = false
    }

    if (msg.spreader_left_extend_mm !== undefined) {
      resolved.spreader_left_extend_mm = msg.spreader_left_extend_mm;
    }
    else {
      resolved.spreader_left_extend_mm = 0.0
    }

    if (msg.spreader_right_extend_mm !== undefined) {
      resolved.spreader_right_extend_mm = msg.spreader_right_extend_mm;
    }
    else {
      resolved.spreader_right_extend_mm = 0.0
    }

    if (msg.spreader_side_shift_mm !== undefined) {
      resolved.spreader_side_shift_mm = msg.spreader_side_shift_mm;
    }
    else {
      resolved.spreader_side_shift_mm = 0.0
    }

    if (msg.mast_tilt_angle_deg !== undefined) {
      resolved.mast_tilt_angle_deg = msg.mast_tilt_angle_deg;
    }
    else {
      resolved.mast_tilt_angle_deg = 0.0
    }

    if (msg.wheel_angle_deg !== undefined) {
      resolved.wheel_angle_deg = msg.wheel_angle_deg;
    }
    else {
      resolved.wheel_angle_deg = 0.0
    }

    if (msg.mast_height_mm !== undefined) {
      resolved.mast_height_mm = msg.mast_height_mm;
    }
    else {
      resolved.mast_height_mm = 0.0
    }

    if (msg.active_id !== undefined) {
      resolved.active_id = msg.active_id;
    }
    else {
      resolved.active_id = 0
    }

    return resolved;
    }
};

module.exports = ForkliftStatus;
