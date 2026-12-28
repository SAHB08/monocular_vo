#include <opencv2/opencv.hpp>
#include <iostream>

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

int main()
{
    double fx = 500, fy = fx, cx = 320, cy = 240;
    
    cv::Point3d Pa{0, 0, 2};
    cv::Point2d uva = project(Pa, fx, fy, cx, cy);

    std::cout << "UV coordinates for (0, 0, 2): " << uva << std::endl;

    cv::Point3d Pb{0.5, 0, 2};
    cv::Point2d uvb = project(Pb, fx, fy, cx, cy);
    std::cout << "UV coordinates for (0.5, 0, 2): " << uvb << std::endl;

    std::cout << "Part 2" << std::endl << std::endl;
    cv::Matx33d R1{1,0,0, 0,1,0, 0,0,1};
    cv::Point3d Pw1{0,0,0};
    cv::Vec3d t1{0,0,2};

    cv::Point3d Pt1 = transform(Pw1, R1, t1);
    std::cout << "Transformed Point: " << Pt1 << std::endl;
    cv::Point2d uvt1 = project(Pt1, fx, fy, cx, cy);
    std::cout << "UV coordinates for " << Pt1 << ": " << uvt1 << std::endl;

    std::cout << "Part 3" << std::endl << std::endl;
    cv::Matx33d R2{0,0,1, 0,1,0, -1,0,0};
    cv::Point3d Pw2{1,0,0};
    cv::Vec3d t2{0,0,2};

    cv::Point3d Pt2 = transform(Pw2, R2, t2);
    std::cout << "Transformed Point: " << Pt2 << std::endl;
    cv::Point2d uvt2 = project(Pt2, fx, fy, cx, cy);
    std::cout << "UV coordinates for " << Pt2 << ": " << uvt2 << std::endl;

    std::cout << "Part 4" << std::endl << std::endl;
    cv::Point3d Pw3{1,2,1};

    cv::Point3d Pt3 = transform(Pw3, R2, t2);
    std::cout << "Transformed Point: " << Pt3 << std::endl;
    cv::Point2d uvt3 = project(Pt3, fx, fy, cx, cy);
    std::cout << "UV coordinates for " << Pt3 << ": " << uvt3 << std::endl;

    

    return 0;
}