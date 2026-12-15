#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

#define KERNEL9x9                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(9, 9))
#define KERNEL7x7                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7))
#define KERNEL5x5                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5))
#define KERNEL3x3                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3))
#define SIZE9x9                   cv::Size(9, 9)
#define SIZE7x7                   cv::Size(7, 7)
#define SIZE5x5                   cv::Size(5, 5)
#define SIZE3x3                   cv::Size(3, 3)

cv::Mat Img2Result(cv::Mat img, uint8_t Count);
std::vector<std::vector<cv::Point>> Result2Contours(cv::Mat result, uint8_t Count);
void Contours2Ball(cv::Mat img_result, std::vector<std::vector<cv::Point>> fliter_contours, uint8_t Count);

int main(void)
{
    uint8_t Count;

    for (Count=1 ; Count<=5 ; Count++)
    {
        cv::Mat img, img_result;
        img = cv::imread(std::string(PROJECT_DIR) + "/Picture/" + std::to_string(Count) + ".jpg");
        img.copyTo(img_result);

        auto result = Img2Result(img, Count);                   // 预处理
        auto contours = Result2Contours(result, Count);         // 提取轮廓
        Contours2Ball(img_result, contours, Count);             // 条件筛选
        
    }

    return 0;
}

cv::Mat Img2Result(cv::Mat img, uint8_t Count)
{
    cv::Mat blur, gray, hsv, hsv_green, canny, erode, dilation, diff, result;

    auto HAV_LOW = cv::Scalar(0, 0, 0);
    auto HSV_HIGH = cv::Scalar(255, 255, 255);
    auto BLUR_SIZE = SIZE3x3;
    auto KERNEL1 = KERNEL3x3;
    auto KERNEL2 = KERNEL3x3;
    auto canny_low = 10;
    auto canny_high = 30;

    switch (Count)                                              // 每张图单独设置预处理参数
    {
        case 1:
                HAV_LOW = cv::Scalar(22, 43, 45);
                HSV_HIGH = cv::Scalar(99, 255, 255);
                BLUR_SIZE = SIZE7x7;
                KERNEL1 = KERNEL5x5;
                KERNEL2 = KERNEL3x3;
                canny_low = 12;
                canny_high = 30;
                break;
        case 2:
                HAV_LOW = cv::Scalar(26, 43, 45);
                HSV_HIGH = cv::Scalar(99, 255, 255);
                BLUR_SIZE = SIZE7x7;
                KERNEL1 = KERNEL9x9;
                KERNEL2 = KERNEL3x3;
                canny_low = 12;
                canny_high = 30;
                break;
        case 3:
                HAV_LOW = cv::Scalar(29, 60, 45);
                HSV_HIGH = cv::Scalar(99, 255, 200);
                BLUR_SIZE = SIZE7x7;
                KERNEL1 = KERNEL3x3;
                KERNEL2 = KERNEL3x3;
                canny_low = 12;
                canny_high = 30;
                break;
        case 4:
                HAV_LOW = cv::Scalar(29, 80, 120);
                HSV_HIGH = cv::Scalar(60, 180, 185);
                BLUR_SIZE = SIZE7x7;
                KERNEL1 = KERNEL5x5;
                KERNEL2 = KERNEL3x3;
                canny_low = 7;
                canny_high = 22;
                break;
        case 5:
                HAV_LOW = cv::Scalar(14, 35, 55);
                HSV_HIGH = cv::Scalar(50, 180, 255);
                BLUR_SIZE = SIZE7x7;
                KERNEL1 = KERNEL5x5;
                KERNEL2 = KERNEL3x3;
                canny_low = 13;
                canny_high = 39;
    }

    cv::blur(img, blur, BLUR_SIZE);
    cv::cvtColor(blur, gray, cv::COLOR_BGR2GRAY);
    cv::cvtColor(blur, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, HAV_LOW, HSV_HIGH, hsv_green);
    cv::Canny(gray, canny, canny_low, canny_high, 3);               // 提取边缘，用于与HSV提取的前景做差，消除粘连
    cv::dilate(canny, dilation, KERNEL1, cv::Point(-1, -1), 1);
    diff = hsv_green - dilation;
    cv::morphologyEx(diff, result, cv::MORPH_OPEN, KERNEL2);

    // 保存各步骤产物，便于调参
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "hsv过滤" + ".jpg", hsv_green);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "canny边缘" + ".jpg", canny);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "边缘膨胀" + ".jpg", dilation);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "做差" + ".jpg", diff);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "做差结果" + ".jpg", result);

    return result; 
}

std::vector<std::vector<cv::Point>> Result2Contours(cv::Mat result, uint8_t Count)
{
    double AreaMax=100000.0, AreaMin=1.0;
    std::vector<std::vector<cv::Point>> contours;
    std::vector<std::vector<cv::Point>> fliter_contours;

    switch (Count)                                  // 每张图单独设置面积过滤阈值
    {
        case 1:
            AreaMax = 40000.0;
            AreaMin = 16000.0;
            break;
        case 2:
            AreaMax = 22000.0;
            AreaMin = 7000.0;
            break;
        case 3:
            AreaMax = 18000.0;
            AreaMin = 7000.0;
            break;
        case 4:
            AreaMax = 16000.0;
            AreaMin = 5000.0;
            break;
        case 5:
            AreaMax = 14000.0;
            AreaMin = 2000.0;
            break;
    }

    cv::findContours(result, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());
    for (int m=0 ; m<contours.size() ; m++)
    {
        if (cv::contourArea(contours[m])<AreaMax && cv::contourArea(contours[m])>AreaMin)
        {
                fliter_contours.push_back(contours[m]);
        }
    }

    return fliter_contours;
}

void Contours2Ball(cv::Mat img_result, std::vector<std::vector<cv::Point>> fliter_contours, uint8_t Count)
{
    uint8_t BallNum = 0;

    for (int n=0 ; n<fliter_contours.size() ; n++)
    {
        cv::Point2f pts[6];
        auto Temp = cv::minAreaRect(fliter_contours[n]);
        Temp.points(pts);
        double proportion = Temp.size.height<Temp.size.width ?             // 计算长边与短边之比
                            Temp.size.width/Temp.size.height : 
                            Temp.size.height/Temp.size.width;

        if (proportion > 2.4)                                              // 过于狭长的矩形作为干扰过滤
            continue;

        else if (proportion <= 1.4)                                        // 近似正方形判断为单个弹丸
        {
            BallNum += 1;

            for (int i=0 ; i<4 ; i++)
            {
                cv::line(img_result, pts[i], pts[(i+1)%4], cv::Scalar(0, 0, 255), 3); 
            }
        }

        else if (proportion > 1.4)                                         // 比例合适的矩形认为发生了粘连
        {
            BallNum += 2;

            if (Temp.size.height > Temp.size.width)                        // 检查旋转矩形的角点排序类型
            {                                                              // 按对应顺序绘制
                pts[4] = pts[1];
                pts[5] = pts[2];
                pts[1] = (pts[0] + pts[4]) / 2;                            // 取两长边中点连线分割粘连
                pts[2] = (pts[3] + pts[5]) / 2;
                    
                cv::line(img_result, pts[0], pts[4], cv::Scalar(0, 0, 255), 3); 
                cv::line(img_result, pts[4], pts[5], cv::Scalar(0, 0, 255), 3); 
                cv::line(img_result, pts[5], pts[3], cv::Scalar(0, 0, 255), 3);
                cv::line(img_result, pts[3], pts[0], cv::Scalar(0, 0, 255), 3);
                cv::line(img_result, pts[1], pts[2], cv::Scalar(0, 0, 255), 3); 
            }

            else
            {
                pts[4] = pts[2];
                pts[5] = pts[3];
                pts[2] = (pts[1] + pts[4]) / 2;
                pts[3] = (pts[0] + pts[5]) / 2;
                    
                cv::line(img_result, pts[0], pts[1], cv::Scalar(0, 0, 255), 3); 
                cv::line(img_result, pts[1], pts[4], cv::Scalar(0, 0, 255), 3); 
                cv::line(img_result, pts[4], pts[5], cv::Scalar(0, 0, 255), 3);
                cv::line(img_result, pts[5], pts[0], cv::Scalar(0, 0, 255), 3);
                cv::line(img_result, pts[2], pts[3], cv::Scalar(0, 0, 255), 3); 
            }

        }
            
    }
    
    cv::putText(img_result, "BallNum:" + std::to_string(BallNum), cv::Point(50, 150), 0, 5, cv::Scalar(0, 0, 255), 4);
    cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "计数结果" + ".jpg", img_result);
}
