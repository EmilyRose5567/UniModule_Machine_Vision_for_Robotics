#pragma once
#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

class detectObject{
private:
    Mat img;

public:
    detectObject(Mat& img);
    Rect findRectangle();

};

