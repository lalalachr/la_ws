#include <opencv2/opencv.hpp>
#include <string>
#include <ros/ros.h>
#include <sys/stat.h>
#include <vector>
#include "hck.hpp"
using namespace cv;
using namespace std;

// 创建目录
bool createDirectory(const string &path)
{
    struct stat info;
    if (stat(path.c_str(), &info) != 0)
    {
        if (mkdir(path.c_str(), 0755) != 0)
        {
            printf("无法创建目录: %s\n", path.c_str());
            return false;
        }
    }
    else if (!(info.st_mode & S_IFDIR))
    {
        printf("%s 存在但不是目录\n", path.c_str());
        return false;
    }
    return true;
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "hck_pic");
    ros::NodeHandle n("~"); 

    // 定义七个相机的RTSP地址和保存路径
    vector<string> camera_urls = {
        "rtsp://admin:a1234567@192.168.8.14",
        "rtsp://admin:a1234567@192.168.8.15",
        "rtsp://admin:a1234567@192.168.8.16",
        "rtsp://admin:a1234567@192.168.8.17",
        "rtsp://admin:a1234567@192.168.8.18",
        "rtsp://admin:a1234567@192.168.8.19",
        "rtsp://admin:a1234567@192.168.8.20"};

    // 从launch文件读取相机开关状态和保存路径
    vector<bool> camera_enabled(7, false);
    vector<string> save_paths(7, "");
    for (size_t i = 0; i < 7; ++i)
    {
        string enabled_param = "camera" + to_string(i + 1) + "_enabled";
        string path_param = "camera" + to_string(i + 1) + "_save_path";
        bool temp_enabled;
        n.param(enabled_param, temp_enabled, false); // 使用临时变量
        camera_enabled[i] = temp_enabled;
        n.param(path_param, save_paths[i], string("../images/camera" + to_string(i + 1) + "/"));
    }
    
    // int lalala;
    // n.param("lalala", lalala, 1);
    // ROS_INFO("lalala: %d", lalala);

    // 初始化相机
    vector<VideoCapture> captures;
    for (size_t i = 0; i < camera_urls.size(); ++i)
    {
        if (camera_enabled[i])
        {
            VideoCapture cap(camera_urls[i]);
            if (!cap.isOpened())
            {
                ROS_ERROR("无法打开相机 %zu: %s", i + 1, camera_urls[i].c_str());
            }
            else
            {
                ROS_INFO("相机 %zu 已连接 FPS: %f", i + 1, cap.get(CAP_PROP_FPS));
                // 创建保存目录
                if (!createDirectory(save_paths[i]))
                {
                    cap.release();
                }
                else
                {
                    captures.push_back(cap);
                }
            }
        }
        else
        {
            ROS_INFO("相机 %zu 已禁用", i + 1);
            captures.emplace_back(); // 占位空对象
        }
    }

    // 设置每秒捕获2张图片
    ros::Rate loop_rate(90); // 2Hz
    ros::Time last_capture_time = ros::Time::now();
    while (n.ok())
    {
        for (size_t i = 0; i < captures.size(); ++i)
        {
            if (camera_enabled[i] && captures[i].isOpened())
            {
                Mat img;
                if (captures[i].read(img))
                {

                    // // 显示视频流
                    string window_name = "Camera " + to_string(i + 1);
                    imshow(window_name, img);
                    waitKey(1);
                    // 保存图片
                    if ((ros::Time::now() - last_capture_time).toSec() >=0.5)
                    {
                        string img_name = save_paths[i] + to_string(std::time(nullptr)) + ".jpg";
                        imwrite(img_name, img);
                        printf("相机 %zu 保存图片: %s\n", i + 1, img_name.c_str());
                        last_capture_time = ros::Time::now(); // 更新上次捕获时间
                    }
                }
                else
                {
                    printf("相机 %zu 无法读取帧\n", i + 1);
                }
            }
        }

        ros::spinOnce();
        loop_rate.sleep();
    }

    // 释放资源
    for (auto &cap : captures)
    {
        if (cap.isOpened())
        {
            cap.release();
        }
    }
    destroyAllWindows();
    return 0;
}