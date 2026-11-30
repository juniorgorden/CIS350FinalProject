#include "timeComp.h"

    string bigOEstimate(const vector<SampleTime>& times) {
        if (times.size() < 2) {
            return "Insufficient Data"; //Must have at least 2 input sizes to work
        }
        const SampleTime& start = times.front();
        const SampleTime& end = times.back();
        auto inputStart = static_cast<double>(start.inputSize);
        auto inputEnd = static_cast<double>(end.inputSize);

        if (inputStart <= 0.0 || inputEnd <= start.inputSize || start.averageRuntime <= 0.0 || end.averageRuntime <= 0.0) {
            return "Invalid Input Values"; //inputSize must increase and be > 0
        }

        double sizeRatio = inputEnd / inputStart;
        double timeRatio = end.averageRuntime / start.averageRuntime;
        double exponent = log(timeRatio) / log(sizeRatio); //Log of time ratio /log of size ratio
        double logFactor = log2(sizeRatio); //Binary log (base 2) of size ratio in base 2

        if (exponent <= 0.25) {
            return "O(1)";
        }

        if (exponent <= 0.75) {
            return "O(log n)";
        }

        if (exponent <= 1.15) {
            return "O(n)";
        }

        if (logFactor > 1.0 && timeRatio <= sizeRatio * logFactor * 1.25) {
            return "O(n log n)";
        }

        if (exponent <= 2.35 ){
            return "O(n^2)";
            }
        return "Beyond O(n^2)";
    }


