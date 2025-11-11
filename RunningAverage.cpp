#include "RunningAverage.h"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

void runRunningAverage(VideoCapture& cap, double alpha) {
    Mat currentFrame, currentGray, backgroundModel, foregroundMask, foreground;

    // Capture the first frame
    cap >> currentFrame;
    if (currentFrame.empty()) {
        cerr << "Error: Could not read the first frame." << endl;
        return;
    }

    // Convert to grayscale and initialize the background model as float
    cvtColor(currentFrame, currentGray, COLOR_BGR2GRAY);
    currentGray.convertTo(backgroundModel, CV_32F);

    // Create resizable window for display
    const string windowName = "Running Average";
    namedWindow(windowName, WINDOW_NORMAL);
    resizeWindow(windowName, 640, 480);

    // Prepare foreground mask/frame
    foreground = Mat::zeros(currentFrame.size(), currentFrame.type());

    while (true) {
        cap >> currentFrame;
        if (currentFrame.empty()) break;

        cvtColor(currentFrame, currentGray, COLOR_BGR2GRAY);

        // Update background model using running average
        accumulateWeighted(currentGray, backgroundModel, alpha);

        // Compute foreground mask
        Mat backgroundUint;
        backgroundModel.convertTo(backgroundUint, CV_8U);
        absdiff(currentGray, backgroundUint, foregroundMask);

        // Threshold and clean noise
        threshold(foregroundMask, foregroundMask, 25, 255, THRESH_BINARY);
        morphologyEx(foregroundMask, foregroundMask, MORPH_CLOSE,
                     getStructuringElement(MORPH_ELLIPSE, Size(7, 7)));

        // Apply mask to original frame
        foreground.setTo(Scalar(0, 0, 0));
        bitwise_and(currentFrame, currentFrame, foreground, foregroundMask);

        // Resize for display only
        Mat displayFrame;
        resize(foreground, displayFrame, Size(640, 480));
        imshow(windowName, displayFrame);

        // Exit on ESC key
        char key = (char)waitKey(25);
        if (key == 27) break;
    }
}
