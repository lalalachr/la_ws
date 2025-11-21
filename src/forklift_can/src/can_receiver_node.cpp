#include <ros/ros.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <string>

#include "forklift_can/forklift_protocol.hpp"
#include "forklift_can/ForkliftStatus.h"

using namespace forklift;

// 打开 SocketCAN 接口
static int open_can_socket(const std::string& ifname) {
    int sock = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (sock < 0) {
        perror("socket");
        throw std::runtime_error("open CAN socket failed");
    }

    struct ifreq ifr;
    std::strncpy(ifr.ifr_name, ifname.c_str(), IFNAMSIZ - 1);
    if (ioctl(sock, SIOCGIFINDEX, &ifr) < 0) {
        perror("ioctl SIOCGIFINDEX");
        close(sock);
        throw std::runtime_error("SIOCGIFINDEX failed");
    }

    struct sockaddr_can addr{};
    addr.can_family = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(sock);
        throw std::runtime_error("bind CAN failed");
    }

    // 设置非阻塞
    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
    return sock;
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "can_receiver_node");
    ros::NodeHandle nh("~");

    std::string can_if = "can0";
    nh.param<std::string>("can_if", can_if, "can0");

    int sock = -1;
    try {
        sock = open_can_socket(can_if);
    } catch (const std::exception& e) {
        ROS_FATAL("CAN open failed: %s", e.what());
        return 1;
    }

    ros::Publisher pub = nh.advertise<forklift_can::ForkliftStatus>("/forklift/status", 20);

    ForkliftProtocol proto;
    ForkliftStatus status;

    // 可通过 rosparam 禁用某些 ID
    XmlRpc::XmlRpcValue rx_map;
    if (nh.getParam("rx_enable", rx_map) && rx_map.getType() == XmlRpc::XmlRpcValue::TypeStruct) {
        for (auto it = rx_map.begin(); it != rx_map.end(); ++it) {
            std::string key = it->first;
            int id = std::strtol(key.c_str(), nullptr, 0);
            bool on = static_cast<bool>(it->second);
            proto.rx_enable[id] = on;
        }
        ROS_INFO("[can_receiver] rx_enable map loaded (%d entries).", (int)rx_map.size());
    }

    ros::Rate rate(200); // 200Hz 轮询速率

    while (ros::ok()) {
        struct can_frame frame{};
        ssize_t nbytes = read(sock, &frame, sizeof(frame));
        if (nbytes == (ssize_t)sizeof(frame)) {
            if (proto.parseFrame(frame, status)) {
                forklift_can::ForkliftStatus msg;

                // ---------- ID10 ----------
                msg.battery_soc = status.battery_soc;
                msg.battery_voltage_internal = status.battery_voltage_internal;
                msg.battery_voltage_out = status.battery_voltage_out;

                // ---------- ID34 ----------
                msg.remote_control_mode = status.remote_control_mode;
                msg.remote_heartbeat = status.remote_heartbeat;

                // ---------- ID36 ----------
                msg.spreader_left_extend_mm  = status.spreader_left_extend_mm;
                msg.spreader_right_extend_mm = status.spreader_right_extend_mm;
                msg.spreader_side_shift_mm   = status.spreader_side_shift_mm;
                msg.mast_tilt_angle_deg      = status.mast_tilt_angle_deg;

                // ---------- ID37 ----------
                msg.wheel_angle_deg = status.wheel_angle_deg;
                msg.mast_height_mm      = status.mast_height_mm;

                // ---------- 状态 ----------
                msg.active_id = status.active_id;

                pub.publish(msg);

                ROS_DEBUG("[CAN RX] ID:0x%X dlc:%d", frame.can_id, frame.can_dlc);
            }
        }

        ros::spinOnce();
        rate.sleep();
    }

    if (sock >= 0) close(sock);
    return 0;
}
