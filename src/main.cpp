#include <iostream>
#include <opencv2/opencv.hpp>
using namespace std;
int main()
{
    cv::Mat img = cv::imread("/home/hept/Downloads/monke.jpg");
    if(img.empty())
    {
        cerr << "Error: Image Didnt Load" << endl;
        return -1;
    }
    cv::imshow("monke viewer", img);
    cv::waitKey(0);
    cout << CV_VERSION << endl;
    return 0;
}