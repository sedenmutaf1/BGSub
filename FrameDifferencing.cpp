#include "FrameDifferencing.h"
#include <iostream>

using namespace cv;
using namespace std;

void runFrameDifferencing(VideoCapture& cap){
    Mat prevFrameGrayscale;
    Mat currentFrame;
    Mat diffMask;
    Mat currentFrameGrayscale;
    Mat foreground = Mat::zeros(currentFrame.size(), currentFrame.type());
    
    cap>>currentFrame;
    cvtColor(currentFrame, prevFrameGrayscale, COLOR_BGR2GRAY);

    while(1){
        cap>>currentFrame;

        if(currentFrame.empty()){
            break;
        }

        cvtColor(currentFrame, currentFrameGrayscale, COLOR_BGR2GRAY);

        //diff mask is created and modified to avodi pixel errors 

        absdiff(prevFrameGrayscale,currentFrameGrayscale,diffMask);
        threshold(diffMask,diffMask, 10,255,THRESH_BINARY);
        //erode(diffMask, diffMask, getStructuringElement(MORPH_ERODE,Size(10,10)));
        //dilate(diffMask, diffMask, getStructuringElement(MORPH_ELLIPSE,Size(5,5)));
        morphologyEx(diffMask, diffMask, MORPH_CLOSE, getStructuringElement(MORPH_ELLIPSE, Size(7,7)));
        //apply the mask
        foreground.setTo(Scalar(0,0,0));
        bitwise_and(currentFrame,currentFrame, foreground, diffMask);

        imshow("Frame Differencing", foreground);

        char c= (char) waitKey(25);

        if(c==27){
            break;
        }

        prevFrameGrayscale = currentFrameGrayscale.clone();

    }
}