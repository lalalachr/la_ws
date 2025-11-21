#include <ros/ros.h>
#include <opencv2/opencv.hpp>
#include <string>
#include <chrono>

using namespace cv;
using namespace std;

int main(int argc, char** argv) {
    ros::init(argc, argv, "hck_video_recorder");
    ros::NodeHandle nh;

    // 使用 FFmpeg 的 TCP 模式连接 RTSP
    setenv("OPENCV_FFMPEG_CAPTURE_OPTIONS", "rtsp_pptransport;tcp", 1);

    string url = "rtsp://admin:a1234567@192.168.8.16/Streaming/Channels/101";
    cv::VideoCapture capture(url, cv::CAP_FFMPEG);

    if (!capture.isOpened()) {
        ROS_ERROR("Failed to open camera stream: %s", url.c_str());
        return -1;
    }
    ROS_INFO("Camera stream opened successfully.");

    double fps = capture.get(cv::CAP_PROP_FPS);
    int width  = (int)capture.get(cv::CAP_PROP_FRAME_WIDTH);
    int height = (int)capture.get(cv::CAP_PROP_FRAME_HEIGHT);
    if (fps < 1 || fps > 120) fps = 25.0;

    ROS_INFO("Video info: width=%d height=%d fps=%.2f", width, height, fps);

    // 输出路径
    time_t t = time(nullptr);
    char filename[128];
    sprintf(filename, "/home/lala/videos/%ld.avi", t);
    string output_path = filename;

    // 使用 MJPG/H.264 编码保存视频
    cv::VideoWriter writer(output_path,
                       cv::VideoWriter::fourcc('M','J','P','G'),
                       fps,
                       cv::Size(width, height));
    // cv::VideoWriter writer;
    // writer.open(output_path,
    //         cv::VideoWriter::fourcc('H','2','6','4'),  // 或 'X','2','6','4'
    //         fps,
    //         cv::Size(width, height),
    //         true);

    if (!writer.isOpened()) {
        ROS_ERROR("Failed to open output file: %s", output_path.c_str());
        return -1;
    }

    ROS_INFO("Start recording and showing video: %s", output_path.c_str());

    cv::namedWindow("Hikvision Stream", cv::WINDOW_NORMAL);
    cv::resizeWindow("Hikvision Stream", 960, 540);

    ros::Rate rate(fps);
    cv::Mat frame;
    int frame_count = 0;

    while (ros::ok()) {
        if (!capture.read(frame)) {
            ROS_WARN("Frame grab failed, retrying...");
            ros::Duration(0.05).sleep();
            continue;
        }

        if (frame.empty()) {
            ROS_WARN_THROTTLE(2.0, "Empty frame received");
            continue;
        }

        writer.write(frame);
        imshow("Hikvision Stream", frame);

        if (cv::waitKey(1) == 27) break;  // ESC退出

        frame_count++;
        ROS_INFO_THROTTLE(2.0, "Recording... %d frames", frame_count);
        rate.sleep();
    }

    writer.release();
    capture.release();
    cv::destroyAllWindows();

    ROS_INFO("Recording finished. Saved to %s", output_path.c_str());
    return 0;
}
