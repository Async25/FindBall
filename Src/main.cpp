#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

#define kernel_close        cv::getStructuringElement(cv::MORPH_RECT, cv::Size(9, 9))
#define gauss_size          cv::Size(5, 5)
#define hsv_low             cv::Scalar(26, 43, 55)
#define hsv_high            cv::Scalar(69, 255, 255)

int Count;

int main(void)
{
    for (Count=1 ; Count<=5 ; Count++)
    {
        cv::Mat img, gauss, hsv, hsv_green;
        img = cv::imread(std::string(PROJECT_DIR) + "/Picture/" + std::to_string(Count) + ".jpg");

        cv::GaussianBlur(img, gauss, gauss_size, 20, 20);
        cv::cvtColor(gauss, hsv, cv::COLOR_BGR2HSV);
        cv::inRange(hsv, hsv_low, hsv_high, hsv_green);

        cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "hsv" + ".jpg", hsv);
        cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "hsv_green" + ".jpg", hsv_green);
    }

    return 0;
}
