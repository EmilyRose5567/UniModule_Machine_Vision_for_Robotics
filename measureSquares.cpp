#include "measureSquares.h"
#include <utility>
#include <opencv2/opencv.hpp>
#include <vector>
#include <random>
#include <numeric>


using namespace cv;
using namespace std;


// Constructor
measureSquares::measureSquares(Mat& img) {
    this->img = img;
    threshold = 255;
}

// Finds a single boundary along a given direction
Point measureSquares::findBoundary(Point current, Point next, string direction, int x, int y, int objectwidth, int objectheight) {
    while (next.x >= 0 && next.x < img.cols && next.y >= 0 && next.y < img.rows && //ensures stays within image
        abs(img.at<uchar>(current.y, current.x) - img.at<uchar>(next.y, next.x)) < threshold) {

        // Make sure the next point is outside the detected object's bounding box
        if (next.x >= x + objectwidth || next.x <= x || next.y >= y + objectheight || next.y <= y) {
            current = next;  // Continue exploring in the current direction
        }

        // Update direction
        if (direction == "y") {
            next = Point(next.x, next.y + 1);
        }
        else if (direction == "x") {
            next = Point(next.x + 1, next.y);
        }
    }
    return current;
}

// Finds eight boundaries (indicating one square)
vector<Point> measureSquares::findBoundaries(Point start, string direction, int x, int y, int objectwidth, int objectheight) {
    vector<Point> boundaries;
    Point current = start;
    Point next = (direction == "y") ? Point(start.x, start.y + 1) : Point(start.x + 1, start.y);

    for (int i = 0; i < 8; i++) {
        Point boundary = findBoundary(current, next, direction,x,y,objectwidth,objectheight);
        boundaries.push_back(boundary);
        if (direction == "y") {
            current = Point(boundary.x, boundary.y + 1);
            next = Point(current.x, current.y + 1);
        }
        else if (direction == "x") {
            current = Point(boundary.x+1, boundary.y);
            next = Point(current.x+1, current.y);
        }
        
    }
    return boundaries;
}

// Measures square dimensions
pair<int,int> measureSquares::measureSquare(Point start,int x, int y, int objectwidth, int objectheight) {
    vector<Point> verticalBoundaries = findBoundaries(start, "y", x,  y,  objectwidth,  objectheight);
    vector<Point> horizontalBoundaries = findBoundaries(start, "x",  x,  y,  objectwidth,  objectheight);

    Point top = (verticalBoundaries[0] + verticalBoundaries[3]) / 2;
    Point bottom = (verticalBoundaries[4] + verticalBoundaries[7]) / 2;
    Point left = (horizontalBoundaries[0] + horizontalBoundaries[3]) / 2;
    Point right = (horizontalBoundaries[4] + horizontalBoundaries[7]) / 2;

    int height = bottom.y - top.y;
    int width = right.x - left.x;
    return make_pair(width, height);
}

//Averages a number of times from random starting points
pair<double,double> measureSquares::squareDimensions(int iterations, int x, int y, int objectwidth, int objectheight)
{
    vector<int> widths;
    vector<int> heights;
    random_device rd;
    default_random_engine generator(rd());
    Size sz = img.size();
    uniform_int_distribution<int> distribution(0, sz.width);
    int totalWidth = 0;
    int totalHeight = 0;
    int count = 0;

    for (int i = 0; i < 500; i++) {
        // Generate random start position for each iteration
        int startX = distribution(generator);
        int startY = distribution(generator);
        while (startX > x && startX < x + objectwidth && startY > y && startY < y + objectheight)
        {
            startX = distribution(generator);
            startY = distribution(generator);
        }
        // Measure the square based on the random start position
        pair<int, int> dimension = measureSquare(Point(startX, startY), x, y, objectwidth, objectheight);

        int width = dimension.first;
        int height = dimension.second;

        widths.push_back(width);
        heights.push_back(height);
        count++;
    }

    // Calculate mean and standard deviation for width
    double width_mean = accumulate(widths.begin(), widths.end(), 0.0) / widths.size();
    double width_sd = 0;
    for (int w : widths) {
        width_sd += pow(w - width_mean, 2);
    }
    width_sd = sqrt(width_sd / widths.size());

    // Calculate mean and standard deviation for height
    double height_mean = accumulate(heights.begin(), heights.end(), 0.0) / heights.size();
    double height_sd = 0;
    for (int h : heights) {
        height_sd += pow(h - height_mean, 2);
    }
    height_sd = sqrt(height_sd / heights.size());

    // Filter out outliers (values more than 2 standard deviations away from the mean)
    vector<int> filtered_widths, filtered_heights;
    for (int i = 0; i < widths.size(); i++) {
        if (abs(widths[i] - width_mean) <= 2 * width_sd) {
            filtered_widths.push_back(widths[i]);
        }
        if (abs(heights[i] - height_mean) <= 2 * height_sd) {
            filtered_heights.push_back(heights[i]);
        }
    }

    // Calculate new average after removing outliers
    double avgWidth = accumulate(filtered_widths.begin(), filtered_widths.end(), 0.0) / filtered_widths.size();
    double avgHeight = accumulate(filtered_heights.begin(), filtered_heights.end(), 0.0) / filtered_heights.size();
    cout << "Average square width: " << avgWidth << ", Average square height: " << avgHeight << endl;
    return make_pair(avgWidth, avgHeight);
}