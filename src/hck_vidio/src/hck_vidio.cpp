#include <ros/ros.h>
#include <opencv2/opencv.hpp>
#include <queue>
#include <thread>
#include <mutex>
#include <atomic>
#include <condition_variable>

using namespace std;
using namespace cv;

std::queue<cv::Mat> frameQueue;
std::mutex mtx;
std::condition_variable cv_frame;
std::atomic<bool> running(true);

// 异步写入线程函数
void writerThreadFunc(string filename, double fps, int width, int height) {
    cv::VideoWriter writer(filename, cv::VideoWriter::fourcc('M','J','P','G'), fps,
                           cv::Size(width, height), true);

    if (!writer.isOpened()) {
        ROS_ERROR("Failed to open VideoWriter: %s", filename.c_str());
        return;
    }

    ROS_INFO("Writer thread started for file: %s", filename.c_str());
    cv::Mat frame;

    while (running || !frameQueue.empty()) {
        std::unique_lock<std::mutex> lock(mtx);
        cv_frame.wait(lock, [] { return !frameQueue.empty() || !running; });

        if (!frameQueue.empty()) {
            frame = frameQueue.front().clone();
            frameQueue.pop();
            lock.unlock();
            writer.write(frame);
        } else {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    }

    writer.release();
    ROS_INFO("Writer thread finished, video saved: %s", filename.c_str());
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "hck_video_recorder");
    ros::NodeHandle nh;

    // 设置 RTSP 传输为 TCP
    setenv("OPENCV_FFMPEG_CAPTURE_OPTIONS", "rtsp_transport;tcp", 1);

    string rtsp_url = "rtsp://admin:a1234567@192.168.8.15/Streaming/Channels/101";
    VideoCapture cap(rtsp_url, cv::CAP_FFMPEG);

    if (!cap.isOpened()) {
        ROS_ERROR("Failed to open RTSP stream: %s", rtsp_url.c_str());
        return -1;
    }

    double fps = cap.get(cv::CAP_PROP_FPS);
    if (fps < 1 || fps > 120) fps = 20.0;  // 降低帧率减轻CPU压力
    int width = (int)cap.get(cv::CAP_PROP_FRAME_WIDTH);
    int height = (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT);

    ROS_INFO("Camera stream opened successfully.");
    ROS_INFO("Video info: width=%d height=%d fps=%.2f", width, height, fps);

    // 输出路径
    time_t t = time(nullptr);   
    char filename[128];
    sprintf(filename, "/home/lala/videos/%ld.mp4", t);
    string output_path = filename;

    // 启动异步写入线程
    std::thread writerThread(writerThreadFunc, output_path, fps, width, height);

    cv::namedWindow("Hikvision Stream", cv::WINDOW_NORMAL);
    cv::resizeWindow("Hikvision Stream", 960, 540);

    ROS_INFO("Start recording and showing video: %s", output_path.c_str());

    int frame_count = 0;
    ros::Rate rate(fps);

    while (ros::ok()) {
        cv::Mat frame;
        if (!cap.read(frame)) {
            ROS_WARN_THROTTLE(2.0, "Frame grab failed, retrying...");
            ros::Duration(0.05).sleep();
            continue;
        }

        if (frame.empty()) continue;

        // 显示
        imshow("Hikvision Stream", frame);
        if (cv::waitKey(1) == 27) break;  // ESC退出

        // 加入队列供写入线程保存
        {
            std::lock_guard<std::mutex> lock(mtx);
            if (frameQueue.size() < 50)  // 限制缓冲队列长度，防止内存过大
                frameQueue.push(frame.clone());
        }
        cv_frame.notify_one();

        frame_count++;
        ROS_INFO_THROTTLE(2.0, "Recording... %d frames (Queue: %lu)", frame_count, frameQueue.size());
        rate.sleep();
    }

    // 停止录制
    running = false;
    cv_frame.notify_all();

    // 等待写线程退出
    if (writerThread.joinable()) writerThread.join();

    cap.release();
    cv::destroyAllWindows();

    ROS_INFO("Recording finished. File saved to %s", output_path.c_str());
    return 0;
}
