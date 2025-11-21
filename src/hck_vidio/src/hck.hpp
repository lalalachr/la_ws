#include <opencv2/opencv.hpp>
#include <string>

using namespace cv;
class HKCapture
{
public:
    cv::Mat GetFrame(const std::string &url);
};