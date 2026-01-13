//This code measures the dimensions of objects in images
//It is preloaded with 4 testing images and 5 validation images
//Start the code and type a number for selection
//Images will pop up showing the image processing. Close to continue.

#include <opencv2/opencv.hpp>
#include <iostream>
#include <opencv2/highgui.hpp>
#include "measureSquares.h"
#include "detectObject.h"

using namespace cv;
using namespace std;

void process(Mat& img,int contrast,int brightness,double objectdepth)
{
    double truelength = 4; //Real length of squares on gridpaper
    
    //Show original image
    namedWindow("Original image", WINDOW_NORMAL);
    resizeWindow("Original image", 1280, 720);
    imshow("Original image", img);
    waitKey(0);
    

    //Identify object
    // Preprocessing
    // Turns to greyscale
    Mat gsimg;
    cvtColor(img, gsimg, COLOR_BGR2GRAY);
    // Increase contrast
    Mat hcimg;
    gsimg.convertTo(hcimg, -1, contrast, brightness);

    //Show processed image
    namedWindow("High contrast for object detection", WINDOW_NORMAL);
    resizeWindow("High contrast for object detection", 1280, 720);
    imshow("High contrast for object detection", hcimg);
    waitKey(0);
    

    //Detect object, shows outlined object
    detectObject object(hcimg);
    Rect rect = object.findRectangle();
    int objectwidth = rect.width;
    int objectheight = rect.height;
    int x = rect.x;
    int y = rect.y;

    //Measures squares avoiding object
    //Preprocessing
    //Increase contrast (but differently)
    Mat hc2img;
    equalizeHist(gsimg, hc2img);
    //Gaussian blur to remove noise
    Mat blur;
    GaussianBlur(hc2img, blur, Size(19, 19), 10);
    //Edge detection
    Mat canny;
    Canny(blur, canny, 100, 200, 5);

    //Show processed image
    namedWindow("Edges detected", WINDOW_NORMAL);
    resizeWindow("Edges detected", 1280, 720);
    imshow("Edges detected", canny);
    waitKey(0);

    //Measure dimensions of grid square
    measureSquares background(canny);
    //500 times from random starting point
    pair<double, double> avgdimension = background.squareDimensions(500, x, y, objectwidth, objectheight);

    double avgWidth = avgdimension.first;
    double avgHeight = avgdimension.second;
    //calculate mm per pixel
    float mmperpixw = truelength / avgWidth;
    float mmperpixh = truelength / avgHeight;
    //calculate object dimensions in mm
    float scaling = (0.006 * objectdepth * objectdepth) - (0.0536 * objectdepth) + 1.5508; //scaling based on depth - see report
    float objectmmw = (mmperpixw * objectwidth)/scaling;
    float objectmmh = (mmperpixh * objectheight)/scaling;

    cout << "Dimensions of object is " << objectmmw << " x " << objectmmh << endl;

    //Display on image
    Mat output = img.clone();
    //Print width
    line(output, Point(x, y + (objectheight / 2)), Point(x + objectwidth, y + (objectheight / 2)), Scalar(0, 0, 255), 2);
    ostringstream widthtext;
    widthtext << fixed << setprecision(2) << objectmmw << " mm";
    string widthText = widthtext.str();
    putText(output, widthText, Point(x, y + (objectheight / 2) - 50), FONT_HERSHEY_COMPLEX, 5, Scalar(0, 0, 255), 2);
    //Print height
    line(output, Point(x + (objectwidth / 2), y), Point(x + (objectwidth / 2), y + objectheight), Scalar(0, 0, 255), 2);
    ostringstream heighttext;
    heighttext << fixed << setprecision(2) << objectmmh << " mm";
    string heightText = heighttext.str();
    putText(output, heightText, Point(x + (objectwidth / 2) + 50, y), FONT_HERSHEY_COMPLEX, 5, Scalar(0, 0, 255), 2);
    //Show object with dimensions on image
    namedWindow("Measured item", WINDOW_NORMAL);
    resizeWindow("Measured item", 1280, 720);
    imshow("Measured item", output);
    waitKey(0);
}

int main()
{
    //Load image
    int choice;
    Mat img;
    cout << "Press 1 for remote, 2 for pen, 3 for coin, 4 for paper, 5 for validation" << endl;
    cin >> choice;
    switch(choice) {
    case 1:
        img = imread("remote.jpg");
        process(img, 2, -50, 15.7);
        break;
    case 2:
        img = imread("pen.jpg");
         process(img, 2, -100, 10);
        
        break;
    case 3:
        img = imread("coin.jpg"); 
        process(img, 1, -100, 1.85);
        break;
    case 4:
        img = imread("paper.jpg");
        process(img, 1, -100, 0.1);
        break;
    case 5:
   
            img = imread("circleflash.jpg");
            process(img, 1, -100, 0.1);
            img = imread("circlenoflash.jpg");
            process(img, 1, -100, 0.1);
            img = imread("20p.jpg");
            process(img, 1, -100, 0.1);
            img = imread("watch.jpg");
            process(img, 1, -100, 0.1);
      
        break;
     }
    return 0;
    }



