#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

#define KERNEL9                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(9, 9))
#define KERNEL7                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7))
#define KERNEL5                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5))
#define KERNEL3                 cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3))
#define BLUR_SIZE               cv::Size(7, 7)
#define HAV_LOW                 cv::Scalar(23, 43, 45)
#define HSV_HIGH                cv::Scalar(99, 255, 255)

cv::Mat Img2Result(cv::Mat img, int Count);

int main(void)
{
    int Count;
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    std::vector<std::vector<cv::Point>> fliter_contours;
    double AreaMax=100000, AreaMin=1;

    for (Count=1 ; Count<=5 ; Count++)
    {
        switch (Count)                          
        {
            case 1:
                AreaMax = 38000.0;
                AreaMin = 16000.0;
                break;
            case 2:
                AreaMax = 20000.0;
                AreaMin = 7000.0;
                break;
            case 3:
                AreaMax = 18000.0;
                AreaMin = 5000.0;
                break;
            case 4:
                /* TODO */
                break;
            case 5:
                /* TODO */
                break;
        }

        cv::Mat img, result, img_result;
        img = cv::imread(std::string(PROJECT_DIR) + "/Picture/" + std::to_string(Count) + ".jpg");
        img.copyTo(img_result);

        result = Img2Result(img, Count);

        cv::findContours(result, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE, cv::Point());
        for (int m=0 ; m<contours.size() ; m++)
        {
            if (cv::contourArea(contours[m])<AreaMax && cv::contourArea(contours[m])>AreaMin)
            {
                fliter_contours.push_back(contours[m]);
            }
        }

        for (int n=0 ; n<fliter_contours.size() ; n++)
        {
            cv::Point2f pts[6];
            cv::RotatedRect Temp = cv::minAreaRect(fliter_contours[n]);
            Temp.points(pts);
            double proportion = Temp.size.height<Temp.size.width ? 
                                Temp.size.width/Temp.size.height : Temp.size.height/Temp.size.width;

            if (proportion > 2.4) continue;

            else if (proportion <= 1.4)
            {
                
                for (int i=0 ; i<4 ; i++)
                {
                   cv::line(img_result, pts[i], pts[(i+1)%4], cv::Scalar(0, 0, 255), 2); 
                }
            }

            else if (proportion > 1.4)
            {
                if (Temp.size.height > Temp.size.width)
                {
                    pts[4] = pts[1];
                    pts[5] = pts[2];
                    pts[1] = (pts[0] + pts[4]) / 2;
                    pts[2] = (pts[3] + pts[5]) / 2;
                    
                    cv::line(img_result, pts[0], pts[4], cv::Scalar(0, 0, 255), 2); 
                    cv::line(img_result, pts[4], pts[5], cv::Scalar(0, 0, 255), 2); 
                    cv::line(img_result, pts[5], pts[3], cv::Scalar(0, 0, 255), 2);
                    cv::line(img_result, pts[3], pts[0], cv::Scalar(0, 0, 255), 2);
                    cv::line(img_result, pts[1], pts[2], cv::Scalar(0, 0, 255), 2); 
                }

                else
                {
                    pts[4] = pts[2];
                    pts[5] = pts[3];
                    pts[2] = (pts[1] + pts[4]) / 2;
                    pts[3] = (pts[0] + pts[5]) / 2;
                    
                    cv::line(img_result, pts[0], pts[1], cv::Scalar(0, 0, 255), 2); 
                    cv::line(img_result, pts[1], pts[4], cv::Scalar(0, 0, 255), 2); 
                    cv::line(img_result, pts[4], pts[5], cv::Scalar(0, 0, 255), 2);
                    cv::line(img_result, pts[5], pts[0], cv::Scalar(0, 0, 255), 2);
                    cv::line(img_result, pts[2], pts[3], cv::Scalar(0, 0, 255), 2); 
                }

            }
            
        }
        
        cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "result" + ".jpg", result);
        cv::imwrite(std::string(PROJECT_DIR) + "/result/" + std::to_string(Count) + "img_result" + ".jpg", img_result);

        contours.clear();
        hierarchy.clear();
        fliter_contours.clear();
    }

    return 0;
}

cv::Mat Img2Result(cv::Mat img, int Count)
{
    cv::Mat blur, gray, hsv, hsv_green, lap, edge, erode, dilation, diff, result;

    //cv::GaussianBlur(img, blur, BLUR_SIZE, 20, 20);
    //cv::bilateralFilter(img, blur, 5, 20, 20);
    cv::blur(img, blur, BLUR_SIZE);
    cv::cvtColor(blur, gray, cv::COLOR_BGR2GRAY);
    cv::cvtColor(blur, hsv, cv::COLOR_BGR2HSV);
    cv::inRange(hsv, HAV_LOW, HSV_HIGH, hsv_green);
    cv::Laplacian(gray, lap, -1, 5);
    cv::threshold(lap, edge, 60, 255, cv::THRESH_BINARY);
    cv::dilate(edge, dilation, KERNEL5, cv::Point(-1, -1), 1);
    //cv::erode(edge, dilation, KERNEL3, cv::Point(-1, -1), 1);
    diff = hsv_green - dilation;
    result = diff;
    //cv::erode(diff, result, KERNEL3, cv::Point(-1, -1), 1);
    cv::morphologyEx(diff, result, cv::MORPH_OPEN, KERNEL5);

    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "hsv_green" + ".jpg", hsv_green);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "lap" + ".jpg", lap);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "dilation" + ".jpg", dilation);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "edge" + ".jpg", edge);
    cv::imwrite(std::string(PROJECT_DIR) + "/test/" + std::to_string(Count) + "diff" + ".jpg", diff);

    return result;
}
