#pragma once
#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

class measureSquares {
private:
    Mat img;
    int threshold;

public:
    measureSquares(Mat& inputImg);
    Point findBoundary(Point current, Point next, string direction, int x, int y, int objectwidth, int objectheight);
    vector<Point> findBoundaries(Point start, string direction, int x, int y, int objectwidth, int objectheight);
    pair<int,int> measureSquare(Point start, int x, int y, int objectwidth, int objectheight);
    pair<double, double> squareDimensions(int iterations, int x, int y, int objectwidth, int objectheight);
};
