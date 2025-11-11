#include "FrameDifferencing.h"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace cv;
using namespace std;

void runFrameDifferencing(VideoCapture& cap) {
    Mat prevGray, currentFrame, currentGray;
    Mat diffMask, foreground;

    // Capture the first frame
    cap >> currentFrame;
    if (currentFrame.empty()) {
        cerr << "Error: Could not read the first frame." << endl;
        return;
    }

    cvtColor(currentFrame, prevGray, COLOR_BGR2GRAY);

    // Create a resizable window for display
    namedWindow("Frame Differencing", WINDOW_NORMAL);
    resizeWindow("Frame Differencing", 640, 480);

    // Prepare foreground mask (same size as the input frame)
    foreground = Mat::zeros(currentFrame.size(), currentFrame.type());

    while (true) {
        cap >> currentFrame;
        if (currentFrame.empty()) break;

        // Convert current frame to grayscale
        cvtColor(currentFrame, currentGray, COLOR_BGR2GRAY);

        // Compute frame difference
        absdiff(prevGray, currentGray, diffMask);

        // Threshold to get binary foreground mask
        threshold(diffMask, diffMask, 10, 255, THRESH_BINARY);

        // Clean up noise with morphological closing
        morphologyEx(diffMask, diffMask, MORPH_CLOSE,
                     getStructuringElement(MORPH_ELLIPSE, Size(7, 7)));

        // Apply mask to original frame
        foreground.setTo(Scalar(0, 0, 0));
        bitwise_and(currentFrame, currentFrame, foreground, diffMask);

        // Resize frame for display without changing processing resolution
        Mat displayFrame;
        resize(foreground, displayFrame, Size(640, 480));
        imshow("Frame Differencing", displayFrame);

        // Exit on ESC key
        char key = (char)waitKey(25);
        if (key == 27) break;

        // Swap current and previous gray frames for next iteration
        std::swap(prevGray, currentGray);
    }
}
