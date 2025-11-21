#include <ros/ros.h>
#include <std_msgs/Int16MultiArray.h>
#include "forklift_can/forklift_protocol.hpp"
#include "forklift_can/controlcan.h"
#include <cstring>

using namespace forklift;

// ===============================================================
// 工具函数：将 can_frame 转换为厂商 SDK 的 VCI_CAN_OBJ
// ===============================================================
static void fill_vendor_from_can_frame(const struct can_frame& f, VCI_CAN_OBJ& obj)
{
    std::memset(&obj, 0, sizeof(VCI_CAN_OBJ));
    if (f.can_id & CAN_EFF_FLAG) {
        obj.ExternFlag = 1;
        obj.ID = f.can_id & CAN_EFF_MASK;
    } else {
        obj.ExternFlag = 0;
        obj.ID = f.can_id & CAN_SFF_MASK;
    }
    if (f.can_id & CAN_RTR_FLAG)
        obj.RemoteFlag = 1;

    obj.SendType = 0;  // 正常发送
    obj.DataLen = f.can_dlc;
    std::memcpy(obj.Data, f.data, f.can_dlc);
}

// ===============================================================
// 主类定义：基于 ControlCAN SDK 的 CAN 发送器
// ===============================================================
class CanSenderVendor
{
public:
    CanSenderVendor(ros::NodeHandle& nh, int dev_type, int dev_idx, int can_idx)
        : nh_(nh), dev_type_(dev_type), dev_idx_(dev_idx), can_idx_(can_idx)
    {
        // // -------------------- 打开设备 --------------------
        // if (VCI_OpenDevice(dev_type_, dev_idx_, 0) != 1) {
        //     ROS_FATAL("VCI_OpenDevice failed!");
        //     throw std::runtime_error("open device failed");
        // }

        // // -------------------- 初始化通道 --------------------
        // VCI_INIT_CONFIG cfg{};
        // cfg.AccCode = 0;
        // cfg.AccMask = 0xFFFFFFFF;
        // cfg.Filter = 1;
        // cfg.Mode = 0;  // 正常模式
        // cfg.Timing0 = 0x01;
        // cfg.Timing1 = 0x1C;  // 250kbps 波特率

        // if (VCI_InitCAN(dev_type_, dev_idx_, can_idx_, &cfg) != 1) {
        //     ROS_FATAL("VCI_InitCAN failed!");
        //     VCI_CloseDevice(dev_type_, dev_idx_);
        //     throw std::runtime_error("init can failed");
        // }

        // if (VCI_StartCAN(dev_type_, dev_idx_, can_idx_) != 1) {
        //     ROS_FATAL("VCI_StartCAN failed!");
        //     VCI_CloseDevice(dev_type_, dev_idx_);
        //     throw std::runtime_error("start can failed");
        // }

        // -------------------- ROS 订阅话题 --------------------
        sub_id1_ = nh_.subscribe("/forklift/cmd/id1", 10, &CanSenderVendor::onID1, this);
        sub_id2_ = nh_.subscribe("/forklift/cmd/id2", 10, &CanSenderVendor::onID2, this);
        sub_id3_ = nh_.subscribe("/forklift/cmd/id3", 10, &CanSenderVendor::onID3, this);

        // -------------------- 心跳定时器 --------------------
        nh_.param("heartbeat_hz", heartbeat_hz_, 20);
        heartbeat_timer_ = nh_.createTimer(
            ros::Duration(1.0 / heartbeat_hz_),
            &CanSenderVendor::heartbeatTimerCb, this);

        ROS_INFO("CANalyst-II sender ready (250kbps, heartbeat %dHz)", heartbeat_hz_);
    }

    ~CanSenderVendor()
    {
        VCI_ResetCAN(dev_type_, dev_idx_, can_idx_);
        VCI_CloseDevice(dev_type_, dev_idx_);
        ROS_INFO("CAN device closed.");
    }

private:
    // ===============================================================
    // 发送通用函数
    // ===============================================================
    void sendFrame(const can_frame& f)
    {
        VCI_CAN_OBJ vobj{};
        fill_vendor_from_can_frame(f, vobj);
        int ret = VCI_Transmit(dev_type_, dev_idx_, can_idx_, &vobj, 1);
        if (ret <= 0)
            ROS_WARN("VCI_Transmit failed (ret=%d)", ret);
        else
            ROS_DEBUG("Sent frame ID=0x%X DLC=%d", f.can_id, f.can_dlc);
    }

    // ===============================================================
    // 定时心跳函数：自动发送 ID1 帧并在 byte7 bit0 翻转
    // ===============================================================
    void heartbeatTimerCb(const ros::TimerEvent&)
    {
        heartbeat_bit_ ^= 1; // 翻转 bit0
        last_id1_cmd_.remote_heartbeat = heartbeat_bit_;
        can_frame f = ForkliftProtocol::packID1(last_id1_cmd_);
        sendFrame(f);
        ROS_DEBUG("Heartbeat toggle -> %d", heartbeat_bit_);
    }

    // ===============================================================
    // 订阅回调：ID1
    // ===============================================================
    void onID1(const std_msgs::Int16MultiArray::ConstPtr& msg)
    {
        if (msg->data.size() < 3) {
            ROS_WARN("ID1 expects [steer, accel%%, brake%%]");
            return;
        }
        last_id1_cmd_.steering_angle = msg->data[0];
        last_id1_cmd_.accel_percent  = msg->data[1];
        last_id1_cmd_.brake_percent  = msg->data[2];
        // 心跳位由定时器维护，这里不修改
    }

    // ===============================================================
    // 订阅回调：ID2
    // ===============================================================
    void onID2(const std_msgs::Int16MultiArray::ConstPtr& msg)
    {
        if (msg->data.size() < 4) {
            ROS_WARN("ID2 expects 4 elements: [forward, backward, right, left]");
            return;
        }

        ID2Command cmd{};
        cmd.handle_forward  = msg->data[0];
        cmd.handle_backward = msg->data[1];
        cmd.handle_right    = msg->data[2];
        cmd.handle_left     = msg->data[3];

        sendFrame(ForkliftProtocol::packID2(cmd));
    }

    // ===============================================================
    // 订阅回调：ID3
    // ===============================================================
    void onID3(const std_msgs::Int16MultiArray::ConstPtr& msg)
    {
        if (msg->data.size() < 40) {
            ROS_WARN("ID3 expects >= 40 bool elements (each 0/1)");
        }

        ID3Command cmd{};
        // 只取前40位布尔量，超出忽略
        auto getBool = [&](size_t idx) {
            if (idx >= msg->data.size()) return false;
            return msg->data[idx] != 0;
        };

        // byte0 灯光信号
        cmd.lamp_outline   = getBool(0);
        cmd.lamp_head      = getBool(1);
        cmd.lamp_high_beam = getBool(2);
        cmd.lamp_spreader  = getBool(3);
        cmd.lamp_mast      = getBool(4);
        cmd.lamp_cabin     = getBool(5);
        cmd.turn_left      = getBool(6);
        cmd.turn_right     = getBool(7);

        // byte1 模式/灯控
        cmd.remote_mode    = getBool(8);
        cmd.parking        = getBool(9);
        cmd.lamp_onekey    = getBool(10);
        cmd.lamp_double_flash = getBool(11);
        cmd.lamp_rear      = getBool(12);

        // byte2 高压/档位
        cmd.hv_enable      = getBool(13);
        cmd.bypass         = getBool(14);
        cmd.horn           = getBool(15);
        cmd.gear_neutral   = getBool(16);
        cmd.gear_reverse   = getBool(17);
        cmd.gear_forward   = getBool(18);

        // byte3 自动旋锁
        cmd.auto_lock_enable = getBool(19);

        // byte4 吊具/急停
        cmd.emergency_stop = getBool(20);
        cmd.spread_extend  = getBool(21);
        cmd.spread_retract = getBool(22);
        cmd.spread_left    = getBool(23);
        cmd.spread_right   = getBool(24);
        cmd.spread_lock    = getBool(25);
        cmd.spread_unlock  = getBool(26);
        cmd.handle_enable  = getBool(27);

        sendFrame(ForkliftProtocol::packID3(cmd));
    }

private:
    // 成员变量
    ros::NodeHandle nh_;
    ros::Subscriber sub_id1_, sub_id2_, sub_id3_;
    ros::Timer heartbeat_timer_;

    int dev_type_;
    int dev_idx_;
    int can_idx_;
    int heartbeat_hz_ = 10;
    uint8_t heartbeat_bit_ = 0;

    ID1Command last_id1_cmd_;  // 保存最近一次 ID1 状态
};

// ===============================================================
// 主函数入口
// ===============================================================
int main(int argc, char** argv)
{
    ros::init(argc, argv, "can_sender_vendor");
    ros::NodeHandle nh("~");

    int device_type = 4;  // VCI_USBCAN2
    int device_index = 0;
    int can_index = 0;

    nh.param("device_type", device_type, device_type);
    nh.param("device_index", device_index, device_index);
    nh.param("can_index", can_index, can_index);

    try {
        CanSenderVendor sender(nh, device_type, device_index, can_index);
        ros::spin();
    } catch (const std::exception& e) {
        ROS_FATAL("can_sender_vendor exception: %s", e.what());
        return 1;
    }

    return 0;
}
