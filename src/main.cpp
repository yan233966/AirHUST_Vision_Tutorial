#include <opencv2/opencv.hpp>
#include <opencv2/opencv.hpp>
void swap_img(cv::Mat& img, cv::Rect rect,int i1,int k1,int i2,int k2) {
    for (int y = rect.y; y < rect.y + rect.height; y++) {
        for (int x = rect.x; x < rect.x + rect.width; x++) {
            cv::Vec3b& pixel = img.at<cv::Vec3b>(y, x);
            std::swap(pixel[i1], pixel[k1]);
        }
    }
    for (int y = rect.y; y < rect.y + rect.height; y++) {
        for (int x = rect.x; x < rect.x + rect.width; x++) {
            cv::Vec3b& pixel = img.at<cv::Vec3b>(y, x);
            std::swap(pixel[i2], pixel[k2]);
        }
    }
}

int main()
{
    cv::Mat img = cv::imread("../data/processed_lena.jpg");
    cv::Rect roi_rect(100, 50, 450, 250);
    swap_img(img, roi_rect,0,1,0,2);
    cv::Rect roi_rect2(50, 300, 150, 350);
    swap_img(img, roi_rect2,0,2,0,0);
    cv::imshow("Image", img);
    cv::waitKey(0);
    cv::imwrite("../data/output/output.png", img);
    return 0;
}
