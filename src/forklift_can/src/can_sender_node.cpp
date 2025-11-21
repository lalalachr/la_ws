#include <ros/ros.h>
#include <std_msgs/Int16MultiArray.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <string>

#include "forklift_can/forklift_protocol.hpp"

using namespace forklift;

static int open_can_socket(const std::string& ifname) {
    int sock = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (sock < 0) {
        perror("socket");
        throw std::runtime_error("open CAN socket failed");
    }
    struct ifreq ifr;
    std::strncpy(ifr.ifr_name, ifname.c_str(), IFNAMSIZ-1);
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
    return sock;
}

class CanSenderNode {
public:
    CanSenderNode(ros::NodeHandle& nh, const std::string& can_if)
    : nh_(nh) {
        sock_ = open_can_socket(can_if);

        // 订阅：ID1、ID2、ID3（Int16MultiArray，见下方映射说明）
        sub_id1_ = nh_.subscribe("/forklift/cmd/id1", 10, &CanSenderNode::onID1, this);
        sub_id2_ = nh_.subscribe("/forklift/cmd/id2", 10, &CanSenderNode::onID2, this);
        sub_id3_ = nh_.subscribe("/forklift/cmd/id3", 10, &CanSenderNode::onID3, this);

        ROS_INFO("[can_sender] ready on %s", can_if.c_str());
    }

    ~CanSenderNode() {
        if (sock_ >= 0) close(sock_);
    }

private:
    // /forklift/cmd/id1: [steering_angle, accel, brake]
    void onID1(const std_msgs::Int16MultiArray::ConstPtr& msg) {
        if (msg->data.size() < 3) {
            ROS_WARN("ID1 expects 3 elements: [steering_angle, accel, brake]");
            return;
        }
        ID1Command cmd{};
        cmd.steering_angle = msg->data[0];
        cmd.accel = static_cast<uint8_t>(std::max<int>(0, std::min<int>(100, msg->data[1]))); // 0-100%
        cmd.brake = static_cast<uint8_t>(std::max<int>(0, std::min<int>(100, msg->data[2]))); // 0-100%
        send(ForkliftProtocol::packID1(cmd));
    }

    // /forklift/cmd/id2: [lift_lever, spread_lever, tilt_lever, lights]
    void onID2(const std_msgs::Int16MultiArray::ConstPtr& msg) {
        if (msg->data.size() < 4) {
            ROS_WARN("ID2 expects 4 elements: [lift_lever, spread_lever, tilt_lever, lights]");
            return;
        }
        ID2Command cmd{};
        cmd.lift_lever   = static_cast<uint16_t>(msg->data[0]);
        cmd.spread_lever = static_cast<uint16_t>(msg->data[1]);
        cmd.tilt_lever   = static_cast<uint16_t>(msg->data[2]);
        cmd.lights       = static_cast<uint8_t>(msg->data[3] & 0xFF);
        send(ForkliftProtocol::packID2(cmd));
    }

    // /forklift/cmd/id3: [auto_mode, spreader_lock, warning_light]
    void onID3(const std_msgs::Int16MultiArray::ConstPtr& msg) {
        if (msg->data.size() < 3) {
            ROS_WARN("ID3 expects 3 elements: [auto_mode, spreader_lock, warning_light]");
            return;
        }
        ID3Command cmd{};
        cmd.auto_mode     = static_cast<uint8_t>(msg->data[0] != 0);
        cmd.spreader_lock = static_cast<uint8_t>(msg->data[1] != 0);
        cmd.warning_light = static_cast<uint8_t>(msg->data[2] != 0);
        send(ForkliftProtocol::packID3(cmd));
    }

    void send(const can_frame& f) {
        ssize_t n = write(sock_, &f, sizeof(f));
        if (n != (ssize_t)sizeof(f)) {
            ROS_WARN("CAN write failed (n=%ld)", (long)n);
        }
    }

private:
    ros::NodeHandle nh_;
    int sock_{-1};
    ros::Subscriber sub_id1_, sub_id2_, sub_id3_;
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "can_sender_node");
    ros::NodeHandle nh("~");

    std::string can_if = "can0";
    nh.param<std::string>("can_if", can_if, "can0");

    try {
        CanSenderNode node(nh, can_if);
        ros::spin();
    } catch (const std::exception& e) {
        ROS_FATAL("can_sender_node failed: %s", e.what());
        return 1;
    }
    return 0;
}
