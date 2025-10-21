#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/core/cuda.hpp>
#include <opencv2/cudaimgproc.hpp>
#include "FrameDifferencing.h"


using namespace cv;
using namespace std;
int main() {
    VideoCapture cap(0);
    if(!cap.isOpened()){
        cout<<"Error capturing the video."<<endl;
        return -1;
    }

    runFrameDifferencing(cap);

    cap.release();
    destroyAllWindows();

    return 0;
}
