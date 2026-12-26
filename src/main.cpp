#include <iostream>
#include <opencv2/opencv.hpp>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include "dataset_loader.h"

int main()
{
    std::string datasetDir = "/home/hept/datasets/rgbd_dataset_freiburg1_xyz";
    
    int64 start = 0;
    int64 end = 0;
    double time_elapsed = 0.0;

    DatasetLoader loader(datasetDir);

    std::cout << "Number of frames loaded: " << loader.size() << std::endl << std::endl;

    if (loader.size() == 0)
    {
        std::cerr << "No frames were loaded" << std::endl;
        return -1;
    }
    std::cout << "Details of the first frame:" << std::endl;
    std::cout << "Timestamp: ";
    std::cout << std::fixed << std::setprecision(6) << loader.getFrame(0).timestamp << std::endl;
    std::cout << "Path: " << loader.getFrame(0).path << std::endl;

    cv::namedWindow("Dataset Viewer");

    for (size_t i = 0; i < loader.size(); i++)
    {
        start = cv::getTickCount();
        const Frame& f = loader.getFrame(i);
        cv::Mat img = cv::imread(f.path);
        if (img.empty())
        {
            std::cerr << "ERROR LOADING IMAGE: " << f.path << "POSSIBLY CORRUPTERD" << std::endl;
            return -1;
        }

        cv::imshow("Dataset Viewer", img);

        
        
        int key = cv::waitKey(30);

        end = cv::getTickCount();
        time_elapsed = (end - start) / cv::getTickFrequency();
        if (i % 30 == 0)
        {
            std::cout << "Time elapsed: " << time_elapsed << std::endl;
            std::cout << "FPS: " << 1/time_elapsed << std::endl;
        }

        if (key == 27)
        {
            break;
        }
    }
    

    return 0;
}