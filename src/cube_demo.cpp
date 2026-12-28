#include <opencv2/opencv.hpp>
#include <iostream>
#include <cmath>

cv::Point2d project(const cv::Point3d& P, double fx, double fy, double cx, double cy)
{
    double u = fx * P.x / P.z + cx;
    double v= fy * P.y / P.z + cy;

    return cv::Point2d(u, v);
}

cv::Point3d transform(const cv::Point3d& Pw, const cv::Matx33d& R, const cv::Vec3d& t)
{
    cv::Vec3d v(Pw.x, Pw.y, Pw.z);
    cv::Vec3d result = R*v + t;
    return result;
}

void draw_cube(std::vector<cv::Point3d>& corners, cv::Matx33d R, cv::Vec3d t,
               double fx, double fy, double cx, double cy)
{
    cv::Mat img(480, 640, CV_8UC3, cv::Scalar(0,0,0));
    
    std::vector<cv::Point> pixels;
    for (int i =0; i < corners.size(); i++)
    {
        cv::Point3d cam = transform(corners[i], R, t);
        cv::Point2d uv = project(cam, fx, fy, cx, cy);
        pixels.push_back(cv::Point(cvRound(uv.x), cvRound(uv.y)));
        //std::cout << "corner" << i << ":" << pixels[i] << std::endl;
        
    }

    cv::line(img, pixels[0], pixels[1], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[1], pixels[2], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[2], pixels[3], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[3], pixels[0], cv::Scalar(0,255,0), 2);

    cv::line(img, pixels[4], pixels[5], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[5], pixels[6], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[6], pixels[7], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[7], pixels[4], cv::Scalar(0,255,0), 2);
    
    cv::line(img, pixels[0], pixels[4], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[1], pixels[5], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[2], pixels[6], cv::Scalar(0,255,0), 2);
    cv::line(img, pixels[3], pixels[7], cv::Scalar(0,255,0), 2);

    cv::imshow("Cube Demo", img);
}

int main()
{
    double fx = 500, fy = fx, cx = 320, cy = 240;
    double angle = 1;
    cv::Point3d p1{-0.5,0.5,0.5}, p2{0.5,0.5,0.5}, p3{0.5,0.5,-0.5}, p4{-0.5,0.5,-0.5}, p5{-0.5,-0.5,0.5}, p6{0.5,-0.5,0.5},p7{0.5,-0.5,-0.5}, p8{-0.5,-0.5,-0.5};
    cv::Vec3d t{0,0,4};

    std::vector<cv::Point3d> corners = {p1,p2,p3,p4,p5,p6,p7,p8};
    cv::namedWindow("Cube Demo");


    int key = 0;
    //Rotating Cube
    while(key != 27)
    {
        double a = angle * CV_PI / 180.0;

        cv::Matx33d R{  std::cos(a),    0,  std::sin(a),
                        0,              1,  0,
                        -std::sin(a),   0,  std::cos(a)};
        draw_cube(corners, R, t, fx, fy, cx, cy);

        angle++;

        key = cv::waitKey(30);
    }

    return 0;
}