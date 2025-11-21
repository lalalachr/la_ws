#include <ros/ros.h>
#include <std_msgs/Int16MultiArray.h>
#include <termios.h>
#include <unistd.h>
#include <map>
#include <string>
#include <vector>
#include <sstream>

// 工具函数：非阻塞读键
int getKey()
{
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    struct timeval tv = {0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    if (select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0)
        ch = getchar();
    else
        ch = -1;
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// 键绑定结构
struct KeyBind {
    std::string target; // "id2" 或 "id3"
    std::vector<int> data; // 要发送的数据
};

int main(int argc, char** argv)
{
    ros::init(argc, argv, "keyboard_controller");
    ros::NodeHandle nh("~");

    ros::Publisher pub_id2 = nh.advertise<std_msgs::Int16MultiArray>("/forklift/cmd/id2", 10);
    ros::Publisher pub_id3 = nh.advertise<std_msgs::Int16MultiArray>("/forklift/cmd/id3", 10);

    // 从 launch 参数读取键映射
    std::map<char, KeyBind> keymap;
    XmlRpc::XmlRpcValue mappings;
    if (nh.getParam("key_mappings", mappings) && mappings.getType() == XmlRpc::XmlRpcValue::TypeStruct) {
        for (auto& kv : mappings) {
            char key = kv.first[0];  // 键名，比如 "w"
            XmlRpc::XmlRpcValue val = kv.second;

            if (val.hasMember("target") && val.hasMember("data")) {
                KeyBind bind;
                bind.target = static_cast<std::string>(val["target"]);
                XmlRpc::XmlRpcValue arr = val["data"];
                if (arr.getType() == XmlRpc::XmlRpcValue::TypeArray) {
                    for (int i = 0; i < arr.size(); ++i)
                        bind.data.push_back(static_cast<int>(arr[i]));
                }
                keymap[key] = bind;
                ROS_INFO("Key [%c] bound to topic [%s] data size=%zu", key, bind.target.c_str(), bind.data.size());
            }
        }
    } else {
        ROS_WARN("No key_mappings found in parameters!");
    }

    ROS_INFO("Keyboard controller started. Press 'q' to quit.");

    ros::Rate loop(50);
    while (ros::ok()) {
        int c = getKey();
        if (c != -1) {
            if (c == 'q') {
                ROS_INFO("Quit keyboard controller.");
                break;
            }

            auto it = keymap.find(static_cast<char>(c));
            if (it != keymap.end()) {
                const auto& bind = it->second;
                std_msgs::Int16MultiArray msg;

                // ✅ 转换 int → int16_t
                msg.data.clear();
                msg.data.reserve(bind.data.size());
                for (auto v : bind.data)
                    msg.data.push_back(static_cast<int16_t>(v));

                if (bind.target == "id2")
                    pub_id2.publish(msg);
                else if (bind.target == "id3")
                    pub_id3.publish(msg);

                std::stringstream ss;
                for (auto d : msg.data) ss << std::hex << d << " ";
                ROS_INFO("Key [%c] -> publish /forklift/cmd/%s [%s]", c, bind.target.c_str(), ss.str().c_str());
            }
        }

        ros::spinOnce();
        loop.sleep();
    }

    return 0;
}
