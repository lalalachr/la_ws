#include <opencv2/opencv.hpp>
#include <string>
#include <ros/ros.h>
#include "hck.hpp"
using namespace cv;
using namespace std;

Mat HKCapture::GetFrame(const string &url)
{
    //读取视频或摄像头

    VideoCapture capture(url);
    if(!capture.isOpened())
    {
     printf("capture open failed!");
    }
    Mat frame;
    capture >> frame;
    if (frame.empty())
    {
        printf("Frame capture failed!");
    }
    return frame;

}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "ros_tutorial_node");
    ros::NodeHandle n;
    
    
    //参照海康获取网络摄像头视频流的格式
    String url = "rtsp://admin:jzx123456@192.168.1.65";
    VideoCapture capture(url);
    if (!capture.isOpened())
    {
        printf("could not load video data...\n");
        return -1;
    }

    // 创建VideoWriter对象
    int codec = VideoWriter::fourcc('X', 'V', 'I', 'D'); // 编码器                                 // 帧率
    double fps = capture.get(CAP_PROP_FPS);
    Size size = Size(capture.get(CAP_PROP_FRAME_WIDTH), capture.get(CAP_PROP_FRAME_HEIGHT));
    string filename = "/home/lala/output2.avi"; // 输出文件名
    
    printf("FPS:%f\n", fps);

    // 初始化VideoWriter 
    printf("init\n");
    VideoWriter writer(filename, codec, fps, size, true);

    ros::Rate loop_rate(fps); // 设置帧率为30帧每秒
    Mat frame, resizedFrame, tempFrame;
    while (n.ok())
    {
        capture.read(frame);
        if (!frame.empty())
        {
            flip(frame, frame, 1);
            
            // // 调整显示窗口大小
            // Mat resizedFrame;
            // resize(frame, resizedFrame, Size(640, 360)); // 将显示窗口大小调整为640x480

            // 创建副本并调整大小
            frame.copyTo(tempFrame); // 创建 frame 的副本
            Size newSize(640, 360);  // 新的显示窗口大小
            resize(tempFrame, resizedFrame, newSize);

            writer.write(frame);

            imshow("video-demo", resizedFrame);
            writer.write(frame);
            char c = waitKey(20 / fps); // 这里等待的时间为1000ms/视频帧率,要不然保存的视频会比原来播放的快.
            if (c == 27)
            {
                break;
            }
        }
        // printf("写入\n");
        ros::spinOnce();
        loop_rate.sleep();
    }
    // 释放VideoWriter
    if (writer.isOpened())
    {
        writer.release();
    }
    return 0;
}
