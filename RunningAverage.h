#pragma once
#include <opencv2/opencv.hpp>


void runRunningAverage(cv::VideoCapture& cap, double alpha = 0.05);