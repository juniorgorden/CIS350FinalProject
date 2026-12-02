#pragma once
#include "GrowthList.h"
#include "SystemRecord.h"

#include <vector>
#include <string>
#include <map>
#include <utility>


using namespace std;

struct BenchmarkResult {

    int recordCount = 0;
    int trials = 0;

    double mapAverage = 0.0;
    double vectorAverage = 0.0;
    double listAverage = 0.0;

    double mapMinimum = 0.0;
    double vectorMinimum = 0.0;
    double listMinimum = 0.0;

    bool resultsMatch = false;
};

class Benchmark {

public:
    //runs benchmarks using increasing input sizes 
    static vector<BenchmarkResult> runBenchmarks(const vector<SystemRecord>& records, const vector<int>& inputSizes = { 1000, 5000, 10000, 50000, 100000 }, int trials = 15);

    static void displayResults(const vector<BenchmarkResult>& results);

    //Saves benchmark results to a csv file 
    static bool saveResults(const vector<BenchmarkResult>& results, const string& filename);

private:
    //creates records for testing.
    static vector<pair<int, YearStats>> createTestData(int targetSize);

    //checks wether both algoriths produce identical results 
    static bool resultsAreEqual(const map<int, YearStats>& mapStats, const GrowthList& listStats);

    //checks whether map and vectors produce identical results
    static bool resultsAreEqual(const map<int, YearStats>& mapStats, const vector<pair<int, YearStats>>& vectorStats);

    static void displayMap(const map<int, YearStats>& stats);

    //builds the map from the test data and returns time in microseconds
    static double timeMapBuild(const vector<pair<int, YearStats>>& data, map<int, YearStats>& result);

    //builds the sorted vector from the test data and returns time in microseconds
    static double timeVectorBuild(const vector<pair<int, YearStats>>& data, vector<pair<int, YearStats>>& result);

    //builds the linked list from the test data and returns time in microseconds
    static double timeListBuild(const vector<pair<int, YearStats>>& data, GrowthList& result);

};
