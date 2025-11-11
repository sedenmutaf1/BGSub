#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/cuda.hpp>
#include <opencv2/cudaimgproc.hpp>
#include "FrameDifferencing.h"
#include "RunningAverage.h"
#include "GaussianRunningAverage.h"


using namespace cv;
using namespace std;
int main() {
    VideoCapture cap("../video.mp4");
    if(!cap.isOpened()){
        cout<<"Error capturing the video."<<endl;
        return -1;
    }

    //runFrameDifferencing(cap);
    
    runRunningAverage(cap);
    //runGaussianRunningAverage(cap);  


    cap.release();
    destroyAllWindows();

    return 0;
}
