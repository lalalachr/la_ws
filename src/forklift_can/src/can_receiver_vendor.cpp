#include <ros/ros.h>
#include <string>
#include <cstring>
#include "forklift_can/forklift_protocol.hpp"
#include "forklift_can/ForkliftStatus.h"

// ======== 官方 SDK 头文件 ========
#include "forklift_can/controlcan.h"

using namespace forklift;

static inline void fill_can_frame_from_vendor(const VCI_CAN_OBJ& vobj, struct can_frame& f)
{
    memset(&f, 0, sizeof(f));
    if (vobj.ExternFlag)
        f.can_id = (vobj.ID & CAN_EFF_MASK) | CAN_EFF_FLAG;
    else
        f.can_id = (vobj.ID & CAN_SFF_MASK);
    if (vobj.RemoteFlag)
        f.can_id |= CAN_RTR_FLAG;

    f.can_dlc = (vobj.DataLen <= 8) ? vobj.DataLen : 8;
    memcpy(f.data, vobj.Data, f.can_dlc);
}

int main(int argc, char** argv)
{
    ros::init(argc, argv, "can_receiver_vendor");
    ros::NodeHandle nh("~");

    int deviceType = 4;   // VCI_USBCAN2 (参考 controlcan.h)
    int deviceIndex = 0;
    int canIndex = 0;     // 通道0
    int baud = 250000;    // 波特率
    nh.param("device_type", deviceType, deviceType);
    nh.param("device_index", deviceIndex, deviceIndex);
    nh.param("can_index", canIndex, canIndex);

    // ---------- 打开设备 ----------
    if (VCI_OpenDevice(deviceType, deviceIndex, 0) != 1) {
        ROS_FATAL("VCI_OpenDevice failed!");
        return 1;
    }

    // ---------- 初始化 CAN ----------
    VCI_INIT_CONFIG cfg;
    cfg.AccCode = 0;
    cfg.AccMask = 0xFFFFFFFF;
    cfg.Filter  = 1;    // 单滤波
    cfg.Mode    = 0;    // 正常模式

    // 250kbps 波特率参数（见 ControlCAN 帮助文档）
    cfg.Timing0 = 0x01;
    cfg.Timing1 = 0x1C;

    if (VCI_InitCAN(deviceType, deviceIndex, canIndex, &cfg) != 1) {
        ROS_FATAL("VCI_InitCAN failed!");
        VCI_CloseDevice(deviceType, deviceIndex);
        return 1;
    }

    if (VCI_StartCAN(deviceType, deviceIndex, canIndex) != 1) {
        ROS_FATAL("VCI_StartCAN failed!");
        VCI_CloseDevice(deviceType, deviceIndex);
        return 1;
    }

    ROS_INFO("CANalyst-II initialized successfully (device %d, channel %d, 250kbps)", deviceIndex, canIndex);

    // ---------- ROS 发布 ----------
    ros::Publisher pub = nh.advertise<forklift_can::ForkliftStatus>("/forklift/status", 20);
    ForkliftProtocol proto;
    ForkliftStatus status;

    ros::Rate rate(200);  // 200Hz 轮询
    while (ros::ok()) {
        VCI_CAN_OBJ rec[200];
        DWORD num = VCI_Receive(deviceType, deviceIndex, canIndex, rec, 200, 10);

        if (num > 0) {
            for (DWORD i = 0; i < num; ++i) {
                struct can_frame f;
                fill_can_frame_from_vendor(rec[i], f);

                if (proto.parseFrame(f, status)) {
                    forklift_can::ForkliftStatus msg;
                    // ---------- ID10 ----------
                    msg.battery_soc = status.battery_soc;
                    msg.battery_voltage_internal = status.battery_voltage_internal;
                    msg.battery_voltage_out = status.battery_voltage_out;

                    // ---------- ID36 ----------
                    msg.spreader_left_extend_mm  = status.spreader_left_extend_mm;
                    msg.spreader_right_extend_mm = status.spreader_right_extend_mm;
                    msg.spreader_side_shift_mm   = status.spreader_side_shift_mm;
                    msg.mast_tilt_angle_deg      = status.mast_tilt_angle_deg;

                    // ---------- ID37 ----------
                    msg.wheel_angle_deg = status.wheel_angle_deg;
                    msg.mast_height_mm  = status.mast_height_mm;

                    msg.active_id = status.active_id;

                    pub.publish(msg);
                }
            }
        }

        ros::spinOnce();
        rate.sleep();
    }

    VCI_ResetCAN(deviceType, deviceIndex, canIndex);
    VCI_CloseDevice(deviceType, deviceIndex);
    return 0;
}
