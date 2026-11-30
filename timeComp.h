#pragma once
#include <cmath>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

struct SampleTime {
    double inputSize;
    double averageRuntime;
};

string bigOEstimate(const vector<SampleTime>& times);