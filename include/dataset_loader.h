#pragma once
#include <string>
#include <vector>

struct Frame
{
    double timestamp;
    std::string path;
};

class DatasetLoader
{
    public:
        DatasetLoader(const std::string& datasetDir);       //loads rgb.txt
        size_t size() const;                                // how many frames?
        const Frame& getFrame(size_t i) const;              // give me frame number i
    private:
        std::vector<Frame> frames_;                         // the vector of frame
};
