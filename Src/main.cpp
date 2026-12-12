#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

#define kernel_9                cv::getStructuringElement(cv::MORPH_RECT, cv::Size(9, 9))
#define kernel_7                cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7))
#define kernel_5                cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5))
#define kernel_3                cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3))
#define gauss_blur_size         cv::Size(7, 7)
#define hsv_low                 cv::Scalar(23, 43, 45)
#define hsv_high                cv::Scalar(99, 255, 255)

int main(void)
{
    int Count;
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;

    for (Count=1 ; Count<=5 ; Count++)
    {
        cv::Mat img, gauss_blur, gray, hsv, hsv_green, lap, edge, erode, dilation, diff, result, img_result;
        img = cv::imread(std::string(PROJECT_DIR) + "/Picture/" + std::to_string(Count) + ".jpg");
        img.copyTo(img_result);

        cv::GaussianBlur(img, gauss_blur, gauss_blur_size, 20, 20);
        cv::cvtColor(gauss_blur, gray, cv::COLOR_BGR2GRAY);
        cv::cvtColor(gauss_blur, hsv, cv::COLOR_BGR2HSV);
        cv::inRange(hsv, hsv_low, hsv_high, hsv_green);
        cv::Laplacian(gray, lap, -1, 5);
        cv::threshold(lap, edge, 60, 255, cv::THRESH_BINARY);
        cv::dilate(edge, dilation, kernel_5, cv::Point(-1, -1), 1);
        diff = hsv_green - dilation;
        cv::erode(diff, result, kernel_5, cv::Point(-1, -1), 1);

        cv::findContours(result, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());
        for (int i = 0; i < contours.size(); i++)
        {
            cv::drawContours(img_result, contours, i, cv::Scalar(0, 0, 255), 4, 8);
        }

        cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "hsv_green" + ".jpg", hsv_green);
        cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "lap" + ".jpg", lap);
        cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "dilation" + ".jpg", dilation);
        cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "edge" + ".jpg", edge);
        cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "diff" + ".jpg", diff);
        cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "result" + ".jpg", result);
        cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "img_result" + ".jpg", img_result);
    }

    return 0;
}
