// 基本的OpenCV程序示例
#include <opencv2/opencv.hpp>

int main() {
    cv::Mat img =cv::imread("../data/input/ranjinle.jpg");
    cv::imshow("Image", img);
    cv::waitKey(0);
    cv::imwrite("../data/input/ranjinle.jpg", img);
    return 0;
}
