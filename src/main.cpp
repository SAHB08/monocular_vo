#include <iostream>
#include <opencv2/opencv.hpp>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

struct Frame
{
    double timestamp;
    string path;
};

vector<Frame> loadFrames(const string& datasetDir)
{
    
    ifstream file(datasetDir + "/rgb.txt");
    if (file.is_open())
    {
        vector<Frame> frames;
        string line;

        while(getline(file, line))
        {
            if (line.empty() || line[0] == '#')
            {
                continue;
            }

            istringstream iss(line);
            double ts;
            string relPath;
            iss >> ts >> relPath;

            Frame f;

            f.timestamp = ts;
            f.path = datasetDir + "/" + relPath;
            frames.push_back(f);
        }
        return frames;
    }
    else
    {
        cerr << "Failed to open file..." << endl;
        return {};
    }
}

int main()
{
    string datasetDir = "/home/hept/datasets/rgbd_dataset_freiburg1_xyz";
    vector<Frame> frames = loadFrames(datasetDir);

    cout << "Number of frames loaded: " << frames.size() << endl << endl;

    if (frames.empty())
    {
        cerr << "No frames were loaded" << endl;
        return -1;
    }
    cout << "Details of the first frame:" << endl;
    cout << "Timestamp: ";
    cout << fixed << setprecision(6) << frames[0].timestamp << endl;
    cout << "Path: " << frames[0].path << endl;


    for (const Frame& f : frames)
    {
        cv::Mat img = cv::imread(f.path);
        if (img.empty())
        {
            cerr << "ERROR LOADING IMAGE: " << f.path << "POSSIBLY CORRUPTERD" << endl;
            return -1;
        }

        cv::imshow("Dataset Viewer", img);
        int key = cv::waitKey(30);
        if (key == 27)
        {
            break;
        }
    }
    

    return 0;
}