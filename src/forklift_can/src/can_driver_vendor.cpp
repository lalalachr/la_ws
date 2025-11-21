#include <ros/ros.h>
#include <std_msgs/Int16MultiArray.h>
#include "forklift_can/forklift_protocol.hpp"
#include "forklift_can/ForkliftStatus.h"
#include "forklift_can/controlcan.h"
#include <thread>
#include <atomic>
#include <cstring>

using namespace forklift;

class CanDriverVendor
{
public:
    CanDriverVendor(ros::NodeHandle& nh, int dev_type, int dev_idx, int can_idx)
        : nh_(nh), dev_type_(dev_type), dev_idx_(dev_idx), can_idx_(can_idx)
    {
        // =================== 打开设备 ===================
        if (VCI_OpenDevice(dev_type_, dev_idx_, 0) != 1)
            throw std::runtime_error("VCI_OpenDevice failed");

        // =================== 初始化通道 ===================
        VCI_INIT_CONFIG cfg{};
        cfg.AccCode = 0;
        cfg.AccMask = 0xFFFFFFFF;
        cfg.Filter = 1;
        cfg.Mode = 0;  // 正常模式
        cfg.Timing0 = 0x01;
        cfg.Timing1 = 0x1C;  // 250kbps

        if (VCI_InitCAN(dev_type_, dev_idx_, can_idx_, &cfg) != 1)
            throw std::runtime_error("VCI_InitCAN failed");

        if (VCI_StartCAN(dev_type_, dev_idx_, can_idx_) != 1)
            throw std::runtime_error("VCI_StartCAN failed");

        ROS_INFO("CANalyst-II initialized successfully (device %d, channel %d, 250kbps)",
                 dev_idx_, can_idx_);

        // =================== 初始化 ROS 接口 ===================
        pub_status_ = nh_.advertise<forklift_can::ForkliftStatus>("/forklift/status", 10);

        sub_id1_ = nh_.subscribe("/forklift/cmd/id1", 10, &CanDriverVendor::onID1, this);
        sub_id2_ = nh_.subscribe("/forklift/cmd/id2", 10, &CanDriverVendor::onID2, this);
        sub_id3_ = nh_.subscribe("/forklift/cmd/id3", 10, &CanDriverVendor::onID3, this);

        // =================== 初始化数据 ===================
        std::memset(&last_id1_cmd_, 0, sizeof(last_id1_cmd_));
        std::memset(&last_id2_cmd_, 0, sizeof(last_id2_cmd_));
        std::memset(&last_id3_cmd_, 0, sizeof(last_id3_cmd_));

        // =================== 定时发送循环 ===================
        nh_.param("heartbeat_hz", heartbeat_hz_, 20); // 默认 20Hz
        send_timer_ = nh_.createTimer(ros::Duration(1.0 / heartbeat_hz_),
                                      &CanDriverVendor::periodicSendCb, this);

        // =================== 接收线程 ===================
        running_.store(true);
        recv_thread_ = std::thread(&CanDriverVendor::recvLoop, this);

        ROS_INFO("CAN driver node started (Tx loop + Rx thread, %dHz).", heartbeat_hz_);
    }

    ~CanDriverVendor()
    {
        running_.store(false);
        if (recv_thread_.joinable()) recv_thread_.join();
        VCI_ResetCAN(dev_type_, dev_idx_, can_idx_);
        VCI_CloseDevice(dev_type_, dev_idx_);
        ROS_INFO("CAN device closed.");
    }

private:
    // =====================================================
    // 通用发送函数
    // =====================================================
    void sendFrame(const can_frame& f)
    {
        VCI_CAN_OBJ obj{};
        std::memset(&obj, 0, sizeof(VCI_CAN_OBJ));
        if (f.can_id & CAN_EFF_FLAG) {
            obj.ExternFlag = 1;
            obj.ID = f.can_id & CAN_EFF_MASK;
        } else {
            obj.ExternFlag = 0;
            obj.ID = f.can_id & CAN_SFF_MASK;
        }
        obj.SendType = 0;
        obj.DataLen = f.can_dlc;
        std::memcpy(obj.Data, f.data, f.can_dlc);

        int ret = VCI_Transmit(dev_type_, dev_idx_, can_idx_, &obj, 1);
        if (ret <= 0)
            ROS_WARN_THROTTLE(2.0, "VCI_Transmit failed (ret=%d, ID=0x%X)", ret, obj.ID);
    }

    // =====================================================
    // 接收循环线程
    // =====================================================
    void recvLoop()
    {
        VCI_CAN_OBJ rec[100];
        ForkliftProtocol proto;
        ForkliftStatus status;

        while (ros::ok() && running_.load())
        {
            int num = VCI_Receive(dev_type_, dev_idx_, can_idx_, rec, 100, 10);
            if (num > 0)
            {
                for (int i = 0; i < num; ++i)
                {
                    can_frame f{};
                    f.can_id  = rec[i].ID | (rec[i].ExternFlag ? CAN_EFF_FLAG : 0);
                    f.can_dlc = rec[i].DataLen;
                    std::memcpy(f.data, rec[i].Data, rec[i].DataLen);

                    proto.parseFrame(f, status);
                }

                forklift_can::ForkliftStatus msg;
                msg.battery_soc = status.battery_soc;
                msg.battery_voltage_out = status.battery_voltage_out;
                msg.remote_control_mode = status.remote_control_mode;
                msg.remote_heartbeat = status.remote_heartbeat;
                msg.wheel_angle_deg = status.wheel_angle_deg;
                msg.mast_tilt_angle_deg = status.mast_tilt_angle_deg;

                pub_status_.publish(msg);
            }
        }
    }

    // =====================================================
    // 周期下发 ID1/ID2/ID3（含心跳）
    // =====================================================
    void periodicSendCb(const ros::TimerEvent&)
    {
        // --- 心跳位翻转 ---
        heartbeat_bit_ ^= 1;
        last_id1_cmd_.remote_heartbeat = heartbeat_bit_;

        // --- 下发三帧 ---
        sendFrame(ForkliftProtocol::packID1(last_id1_cmd_));
        sendFrame(ForkliftProtocol::packID2(last_id2_cmd_));
        sendFrame(ForkliftProtocol::packID3(last_id3_cmd_));
    }

    // =====================================================
    // ROS 回调：更新缓存数据
    // =====================================================
    void onID1(const std_msgs::Int16MultiArray::ConstPtr& msg)
    {
        if (msg->data.size() < 3) return;
        last_id1_cmd_.steering_angle = msg->data[0];
        last_id1_cmd_.accel_percent  = msg->data[1];
        last_id1_cmd_.brake_percent  = msg->data[2];
    }

    void onID2(const std_msgs::Int16MultiArray::ConstPtr& msg)
    {
        // 兼容两种输入：
        // 1) 值模式：4 个数 [forward, backward, tilt_back, tilt_front]，范围 0~1000
        // 2) 原始字节模式：8 个数 [b0,b1,b2,b3,b4,b5,b6,b7]，每个 0~255，小端每两字节组成一个量

        auto clamp1000 = [](int v){ return std::max(0, std::min(1000, v)); };

        if (msg->data.size() == 4) {
            // 值模式
            last_id2_cmd_.handle_forward  = clamp1000(msg->data[0]); // 吊具上升   -> byte1+byte0
            last_id2_cmd_.handle_backward = clamp1000(msg->data[1]); // 吊具下降   -> byte3+byte2
            last_id2_cmd_.handle_right    = clamp1000(msg->data[2]); // 门架后倾   -> byte5+byte4
            last_id2_cmd_.handle_left     = clamp1000(msg->data[3]); // 门架前倾   -> byte7+byte6

            ROS_INFO("ID2 value-mode: fwd=%d back=%d tilt_back=%d tilt_front=%d",
                    last_id2_cmd_.handle_forward,
                    last_id2_cmd_.handle_backward,
                    last_id2_cmd_.handle_right,
                    last_id2_cmd_.handle_left);
        }
        else if (msg->data.size() == 8) {
            // 原始字节模式（Intel 小端：低字节在前）
            auto u8 = [&](size_t i)->uint8_t {
                int val = static_cast<int>(msg->data[i]);
                if (val < 0) val = 0;
                if (val > 255) val = 255;
                return static_cast<uint8_t>(val);
            };

            uint16_t fwd   = static_cast<uint16_t>(u8(0)) | (static_cast<uint16_t>(u8(1)) << 8); // byte1+byte0
            uint16_t back  = static_cast<uint16_t>(u8(2)) | (static_cast<uint16_t>(u8(3)) << 8); // byte3+byte2
            uint16_t tiltB = static_cast<uint16_t>(u8(4)) | (static_cast<uint16_t>(u8(5)) << 8); // byte5+byte4
            uint16_t tiltF = static_cast<uint16_t>(u8(6)) | (static_cast<uint16_t>(u8(7)) << 8); // byte7+byte6

            last_id2_cmd_.handle_forward  = std::min<uint16_t>(1000, fwd);
            last_id2_cmd_.handle_backward = std::min<uint16_t>(1000, back);
            last_id2_cmd_.handle_right    = std::min<uint16_t>(1000, tiltB);
            last_id2_cmd_.handle_left     = std::min<uint16_t>(1000, tiltF);

            ROS_INFO("ID2 raw-bytes: [%u %u %u %u %u %u %u %u] -> fwd=%u back=%u tilt_back=%u tilt_front=%u",
                    u8(0),u8(1),u8(2),u8(3),u8(4),u8(5),u8(6),u8(7),
                    last_id2_cmd_.handle_forward,
                    last_id2_cmd_.handle_backward,
                    last_id2_cmd_.handle_right,
                    last_id2_cmd_.handle_left);
        }
        else {
            ROS_WARN("ID2 expects 4 values (0~1000) OR 8 bytes (0~255). Got size=%zu", msg->data.size());
            return;
        }
    }

    void onID3(const std_msgs::Int16MultiArray::ConstPtr& msg)
    {
        if (msg->data.size() < 8) {
            ROS_WARN("ID3 expects 8 bytes of data (each element = one CAN byte)");
            return;
        }

        // 打印原始消息
        std::stringstream ss;
        for (size_t i = 0; i < msg->data.size(); ++i)
            ss << std::hex << "0x" << (int)(msg->data[i] & 0xFF) << " ";
        ROS_INFO_STREAM("ID3 raw bytes = [" << ss.str() << "]");

        // Intel 小端: byte0 在前，bit7 高位，bit0 低位
        auto getBit = [&](size_t byte_idx, size_t bit_idx) -> bool {
            if (byte_idx >= msg->data.size()) return false;
            return (msg->data[byte_idx] & (1 << bit_idx)) != 0;
        };

        // byte0
        last_id3_cmd_.lamp_outline   = getBit(0, 0); // 示廓灯
        last_id3_cmd_.lamp_head      = getBit(0, 1); // 前大灯
        last_id3_cmd_.lamp_high_beam = getBit(0, 2); // 远光灯
        last_id3_cmd_.lamp_spreader  = getBit(0, 3); // 吊具灯
        last_id3_cmd_.lamp_mast      = getBit(0, 4); // 门架灯
        last_id3_cmd_.lamp_cabin     = getBit(0, 5); // 驾驶室灯
        last_id3_cmd_.turn_left      = getBit(0, 6); // 左转向
        last_id3_cmd_.turn_right     = getBit(0, 7); // 右转向

        // byte1
        last_id3_cmd_.remote_mode    = getBit(1, 0); // 远控模式信号
        last_id3_cmd_.parking        = getBit(1, 1); // 驻车
        last_id3_cmd_.lamp_onekey    = getBit(1, 2); // 一键开灯
        last_id3_cmd_.lamp_double_flash = getBit(1, 3); // 双闪
        last_id3_cmd_.lamp_rear      = getBit(1, 4); // 后照灯
        // bit5-7 保留

        // byte2
        last_id3_cmd_.hv_enable      = getBit(2, 0); // 远控上高压信号
        last_id3_cmd_.bypass         = getBit(2, 1); // 旁通
        // bit2 保留
        last_id3_cmd_.horn           = getBit(2, 3); // 喇叭
        last_id3_cmd_.gear_neutral   = getBit(2, 4); // 空挡
        last_id3_cmd_.gear_reverse   = getBit(2, 5); // 后退档
        last_id3_cmd_.gear_forward   = getBit(2, 6); // 前进档
        // bit7 保留

        // byte3
        last_id3_cmd_.auto_lock_enable = getBit(3, 0); // 自动旋锁使能（整个字节仅bit0）

        // byte4
        last_id3_cmd_.emergency_stop = getBit(4, 0); // 急停按钮
        last_id3_cmd_.spread_extend  = getBit(4, 1); // 吊具伸出
        last_id3_cmd_.spread_retract = getBit(4, 2); // 吊具缩回
        last_id3_cmd_.spread_left    = getBit(4, 3); // 吊具左移
        last_id3_cmd_.spread_right   = getBit(4, 4); // 吊具右移
        last_id3_cmd_.spread_lock    = getBit(4, 5); // 吊具旋锁
        last_id3_cmd_.spread_unlock  = getBit(4, 6); // 吊具解锁
        last_id3_cmd_.handle_enable  = getBit(4, 7); // 手柄使能信号

        // byte5-7 空

        ROS_INFO("ID3 parsed: lamp_outline=%d horn=%d hv_enable=%d emergency_stop=%d handle_enable=%d",
                last_id3_cmd_.lamp_outline,
                last_id3_cmd_.horn,
                last_id3_cmd_.hv_enable,
                last_id3_cmd_.emergency_stop,
                last_id3_cmd_.handle_enable);
    }  

private:
    ros::NodeHandle nh_;
    ros::Publisher pub_status_;
    ros::Subscriber sub_id1_, sub_id2_, sub_id3_;
    ros::Timer send_timer_;
    std::thread recv_thread_;
    std::atomic<bool> running_{false};

    int dev_type_, dev_idx_, can_idx_;
    int heartbeat_hz_ = 20;
    uint8_t heartbeat_bit_ = 0;

    ID1Command last_id1_cmd_;
    ID2Command last_id2_cmd_;
    ID3Command last_id3_cmd_;
};

// =====================================================
// 主函数
// =====================================================
int main(int argc, char** argv)
{
    ros::init(argc, argv, "can_driver_vendor");
    ros::NodeHandle nh("~");

    int device_type = 4;  // CANalyst-II
    int device_index = 0;
    int can_index = 0;

    nh.param("device_type", device_type, device_type);
    nh.param("device_index", device_index, device_index);
    nh.param("can_index", can_index, can_index);

    try {
        CanDriverVendor node(nh, device_type, device_index, can_index);
        ros::spin();
    } catch (const std::exception& e) {
        ROS_FATAL("CAN driver exception: %s", e.what());
        return 1;
    }

    return 0;
}
