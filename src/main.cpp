#include<opencv2/opencv.hpp>

int main()
{
    cv::Mat img = cv::imread("../data/chessboard.png");
    cv::Point2f img_points[4];
    img_points[0] = cv::Point2f(90, 110);
    img_points[1] = cv::Point2f(390, 110);
    img_points[2] = cv::Point2f(390, 410);
    img_points[3] = cv::Point2f(90, 410);
    int target_width = 400;
    int target_height = 300;
    cv::Point2f dst_points[4];
    dst_points[0] = cv::Point2f(0, 0);                    
    dst_points[1] = cv::Point2f(target_width - 1, 0);    
    dst_points[2] = cv::Point2f(target_width - 1, target_height - 1);
    dst_points[3] = cv::Point2f(0, target_height - 1);
    cv::Mat M = cv::getPerspectiveTransform(img_points, dst_points);
    cv::Mat perspective_result;
    cv::warpPerspective(img, perspective_result, M, 
                       cv::Size(target_width, target_height),
                       cv::INTER_LINEAR, cv::BORDER_CONSTANT);
    
    cv::imwrite("../data/output/perspective_result.jpg",perspective_result);
    cv::imshow("Image1",perspective_result);
    cv::Mat M_inv = M.inv(cv::DECOMP_LU);
    cv::Mat inverse_result;
    cv::warpPerspective(perspective_result, inverse_result, M_inv,
                       img.size(),
                       cv::INTER_LINEAR, cv::BORDER_CONSTANT);
    cv::imwrite("../data/output/inverse_result.jpg", inverse_result);
    cv::imshow("Image2",inverse_result);
    cv::waitKey(0);
    return 0;
}
