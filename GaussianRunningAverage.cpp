#include "GaussianRunningAverage.h"
#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/bgsegm.hpp>

using namespace cv;
using namespace std;

void runGaussianRunningAverage(VideoCapture& cap) {
    Mat currentFrame, foregroundMask, foreground;

    // Create MOG2 background subtractor
    Ptr<BackgroundSubtractorMOG2> pBackSub = createBackgroundSubtractorMOG2();
    pBackSub->setHistory(500);       // number of frames for background model
    pBackSub->setVarThreshold(16);   // threshold on Mahalanobis distance
    pBackSub->setDetectShadows(false);

    // Create resizable window for display
    const string windowName = "Gaussian Running Average (MOG2)";
    namedWindow(windowName, WINDOW_NORMAL);
    resizeWindow(windowName, 640, 480);  // display size

    while (true) {
        cap >> currentFrame;
        if (currentFrame.empty()) break;

        // Apply background subtraction
        pBackSub->apply(currentFrame, foregroundMask);

        // Remove noise using morphological closing
        morphologyEx(foregroundMask, foregroundMask, MORPH_CLOSE,
                     getStructuringElement(MORPH_ELLIPSE, Size(7, 7)));

        // Apply mask to the original frame
        foreground = Mat::zeros(currentFrame.size(), currentFrame.type());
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
