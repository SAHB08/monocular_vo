#include "dataset_loader.h"
#include <fstream>
#include <sstream>
#include <iostream>

DatasetLoader::DatasetLoader(const std::string& datasetDir)
{
    std::ifstream file(datasetDir + "/rgb.txt");
    if (file.is_open())
    {
        std::string line;

        while(std::getline(file, line))
        {
            if (line.empty() || line[0] == '#')
            {
                continue;
            }

            std::istringstream iss(line);
            double ts;
            std::string relPath;
            iss >> ts >> relPath;

            Frame f;

            f.timestamp = ts;
            f.path = datasetDir + "/" + relPath;
            frames_.push_back(f);
        }
    }
    else
    {
        std::cerr << "Failed to open file..." << std::endl;
    }
}

size_t DatasetLoader::size() const
{
    return frames_.size();
}

const Frame& DatasetLoader::getFrame(size_t i) const
{
    return frames_[i];
}