// 基本的OpenCV程序示例
#include <opencv2/opencv.hpp>

int main() {
    std::vector<int> pixels;
    std::string token;
    std::ifstream file("../data/pic1.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file!" << std::endl;
        return -1;
    }
    cv::Mat img(1920,1440,CV_8UC3);
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        while (std::getline(iss, token, ',')) {
            try {
                pixels.push_back(std::stoi(token));
            } catch (...) {
                // 跳过非数字内容
            }
        }
    }
    file.close();
    int i = 0;
    for (int y = 0; y < 1920; y++) {
        for (int x = 0; x < 1440; x++) {
            if (i + 2 < pixels.size()) {
                uchar b = static_cast<uchar>(pixels[i]);
                uchar g = static_cast<uchar>(pixels[i + 1]);
                uchar r = static_cast<uchar>(pixels[i + 2]);
                
                img.at<cv::Vec3b>(y, x)[0] = b;  // B
                img.at<cv::Vec3b>(y, x)[1] = g;  // G
                img.at<cv::Vec3b>(y, x)[2] = r;  // R
                
                i+= 3;
            }
        }
    }
    cv::imshow("Image", img);
    cv::waitKey(0);
    cv::imwrite("../data/output/output.png", img);
    return 0;
}
