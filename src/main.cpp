#include<opencv2/opencv.hpp>
cv::Mat rotate(cv::Mat img,double angle,bool x,int origin_rows,int origin_cols)
{
    int rows = img.rows;
    int cols = img.cols;
    double angle_rad = angle/180.0*CV_PI;
    int cols1 = abs(rows * sin(angle_rad)) + abs(cols * cos(angle_rad));
    int rows1 = cvRound(abs(rows * cos(angle_rad)) + abs(cols * sin(angle_rad)));
    if(x)
    {
        cols1=origin_cols;
        rows1=origin_rows;
    }
    cv::Point2f center = cv::Point2f(cols / 2.0, rows / 2.0);
    cv::Mat rotation_matrix = getRotationMatrix2D(center, angle, 1.0);
    rotation_matrix.at<double>(0, 2) += (cols1 - cols) / 2.0;
    rotation_matrix.at<double>(1, 2) += (rows1 - rows) / 2.0;
    cv::Mat pic1;
    warpAffine(
        img,                // 输入图像
        pic1,                // 输出图像
        rotation_matrix,     // 旋转矩阵
        cv::Size(cols1, rows1),
        cv::INTER_LINEAR,
        cv::BORDER_CONSTANT
    );
    return pic1;
}
int main()
{
    cv::Mat img = cv::imread("../data/ranjinle.jpg");
    cv::Mat pic1 = rotate(img,30.0,false,img.rows,img.cols);
    cv::Mat pic2 = rotate(pic1,-30.0,true,img.rows,img.cols);
    cv::imshow("Image1",pic1);
    cv::imshow("Image2",pic2);
    cv::waitKey(0);
    cv::imwrite("../data/output/pic1.png", pic1);
    cv::imwrite("../data/output/pic2.png", pic2);
    return 0;
}
