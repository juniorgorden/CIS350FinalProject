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

	double mapMinimum = 0.0;
	double vectorMinimum = 0.0;

	bool resultsMatch = false;
};

class Benchmark {
public:

	//runs benchmarks using increasing input sizes 
	static vector<BenchmarkResult> runBenchmarks(const vector<SystemRecord>& records, const vector<int>& inputSizes = { 1000,5000,10000,50000,100000 }, int trials = 15);

	//Saves benchmark results to a csv file 

	static bool saveResults(const vector<BenchmarkResult>& results, const string& filename);

	static void displayResults(const vector<BenchmarkResult>& results);

private:

	//creates records for testing.
	static vector<SystemRecord> createTestData(const vector<SystemRecord>& records, int targetSize);

	//checks wether both algoriths produce identical results 

	static bool resultsAreEqual(const map<int, YearStats>& mapStats, const vector<pair<int, YearStats>>& vectorStats);
};