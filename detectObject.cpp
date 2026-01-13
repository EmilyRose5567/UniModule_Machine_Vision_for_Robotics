
#include "detectObject.h"
#include <opencv2/core.hpp>
#include <opencv2/opencv.hpp>

//Constructor
detectObject::detectObject(Mat& img) { this->img = img; }

//Rectangle around object
Rect detectObject::findRectangle()
{
    //Finds contours
    RNG rng(12345);
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(img, contours, hierarchy, RETR_TREE, CHAIN_APPROX_SIMPLE);

    vector<vector<Point>> contours_poly;
    vector<Rect> boundRect;
    vector<Point2f> centers;
    vector<float> radius;

    double maxArea = 0, secondMaxArea = 0;
    int maxIndex = -1, secondMaxIndex = -1;

    // Find the two largest contours - largest is edge of image, assume second largest is object
    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);

        if (area > maxArea) {
            secondMaxArea = maxArea;
            secondMaxIndex = maxIndex;
            maxArea = area;
            maxIndex = i;
        }
        else if (area > secondMaxArea) {
            secondMaxArea = area;
            secondMaxIndex = i;
        }
    }

    Rect rect;

    // Check if a second largest contour exists
    Mat drawing = Mat::zeros(img.size(), CV_8UC3);
    if (secondMaxIndex != -1) {
        vector<Point> poly;
        approxPolyDP(contours[secondMaxIndex], poly, 3, true);
        rect = boundingRect(poly);
        Point2f center;
        float rad;
        minEnclosingCircle(poly, center, rad);

        // Draw rectangle around the second largest contour
        Scalar color = Scalar(0, 255, 0); // Green
        drawContours(drawing, vector<vector<Point>>{poly}, 0, color, 2);
        rectangle(drawing, rect.tl(), rect.br(), color, 2);
    }
    
    //Display contour and rectangle
    namedWindow("Object identified", WINDOW_NORMAL);
    resizeWindow("Object identified", 1280, 720);
    imshow("Object identified", drawing);
    waitKey(0);
    
    return rect;
}
