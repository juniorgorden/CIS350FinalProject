#include "Benchmark.h"
#include "GrowthAnalyzer.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <utility>

using namespace std;
using namespace chrono;

//creates benchmark data by repeating real dataset records 
//Any records beyon the oringal dataset size are fake/synthetuc 

vector<SystemRecord> Benchmark::createTestData(const vector<SystemRecord>& records, int targetSize){

	vector<SystemRecord> testData;

	if (records.empty() || targetSize <= 0) {
		return testData;
	}

	// preallocated data to testData for size targetSize 
	testData.reserve(targetSize);

	for (int i = 0; i < targetSize; i++) {

		//Reuse existing records to create larger test inputs 
		SystemRecord record = records[i % records.size()];

		testData.push_back(record);
	}
	return testData;
}

//Verifies that both approches return idential results/statistics 
bool Benchmark::resultsAreEqual(const map<int, YearStats>& mapStats, const vector<pair<int, YearStats>>& vectorStats) {

	if (mapStats.size() != vectorStats.size()) {
		return false;
	}

	for (size_t i = 0; i < vectorStats.size(); i++) {

		int year = vectorStats[i].first;

		auto it = mapStats.find(year);

		if (it == mapStats.end()) {
			return false;
		}
	
		const YearStats& mapYear = it->second;
		const YearStats& vectorYear =
			vectorStats[i].second;

		// checks if at the same year if they both have the same results
		if (mapYear.docked != vectorYear.docked ||
			mapYear.dockless != vectorYear.dockless ||
			mapYear.scooters != vectorYear.scooters) {

			return false;
		}
	}

	//if they can make it through all previous if statments 
	//then the only remaining answer is true
	return true;
}

// Runs performance tests using increasing input sizes.
vector<BenchmarkResult> Benchmark::runBenchmarks(const vector<SystemRecord>& records, const vector<int>& inputSizes, int trials) {
	vector<BenchmarkResult> results;

	if (records.empty()) {
		cout << "Cannot benchmark: dataset is empty.\n";
		return results;
	}

	if (trials <= 0) {
		cout << "Number of trials must be positive.\n";
		return results;
	}

	cout << "\n========== STARTING BENCHMARKS ==========\n";

	cout << "Trials per input size: "
		<< trials << endl;

	cout << "Timing unit: microseconds\n";

	for (int size : inputSizes) {

		if (size <= 0) {
			cout << "Skipping invalid input size: "
				<< size << endl;
			continue;
		}

		cout << "\nTesting "
			<< size << " records...\n";

		// Create test input.
		vector<SystemRecord> testData = createTestData(records, size);

		vector<double> mapTimes;
		vector<double> vectorTimes;

		bool allResultsMatch = true;

		// Warm-up both algorithms before measurement.
		auto warmMap = GrowthAnalyzer::StatsUsingMap(testData);

		auto warmVector = GrowthAnalyzer::StatsUsingVector(testData);

		if (!resultsAreEqual(warmMap, warmVector)) {
			cout << "ERROR: Algorithms produced different results.\n";
			continue;
		}

		// Repeated trials.
		for (int t = 0; t < trials; t++) {

			map<int, YearStats> mapResult;

			vector<pair<int, YearStats>> vectorResult;

			double mapTime = 0.0;
			double vectorTime = 0.0;

			//Alternate which one goes first to reduce bias (ex: if running 100,000 benchmar test then it will calculaute 200,000 inputs
			//computer could slowdown as more calculations are done therfore it would become a hardware problem and not the true time complexity of algorithm

			if (t % 2 == 0) {

				// if even map first then vector
				auto startMap = steady_clock::now();

				mapResult = GrowthAnalyzer::StatsUsingMap(testData);

				auto endMap = steady_clock::now();

				mapTime = duration<double, micro>(endMap - startMap).count();
			
				auto startVector = steady_clock::now();

				vectorResult = GrowthAnalyzer::StatsUsingVector(testData);

				auto endVector = steady_clock::now();

				vectorTime = duration<double, micro>(endVector - startVector).count();
			}
			else {
				//if odd vector first then map

				auto startVector = steady_clock::now();

				vectorResult = GrowthAnalyzer::StatsUsingVector(testData);

				auto endVector = steady_clock::now();

				vectorTime = duration<double, micro>(endVector - startVector).count();

				auto startMap = steady_clock::now();

				mapResult = GrowthAnalyzer::StatsUsingMap(testData);

				auto endMap = steady_clock::now();

				mapTime = duration<double, micro>(endMap - startMap).count();
			}
			// Save measurements.
			mapTimes.push_back(mapTime);
			vectorTimes.push_back(vectorTime);

			// Check correctness outside the timed sections.
			if (!resultsAreEqual(mapResult, vectorResult)) {
				allResultsMatch = false;
				break;
			}
		}
		if (!allResultsMatch) {
			cout << "ERROR: Results did not match.\n";
			continue;
		}

		// Calculate average execution time.
		double mapAverage = accumulate(mapTimes.begin(), mapTimes.end(), 0.0) / mapTimes.size();

		double vectorAverage = accumulate(vectorTimes.begin(), vectorTimes.end(), 0.0) / vectorTimes.size();

		// Find minimum execution times.
		double mapMinimum = *min_element(mapTimes.begin(), mapTimes.end());

		double vectorMinimum = *min_element(vectorTimes.begin(), vectorTimes.end());

		// Store results.
		BenchmarkResult result;

		result.recordCount = size;
		result.trials = static_cast<int>(mapTimes.size());

		result.mapAverage = mapAverage;
		result.vectorAverage = vectorAverage;

		result.mapMinimum = mapMinimum;
		result.vectorMinimum = vectorMinimum;

		result.resultsMatch = true;

		results.push_back(result);

		cout << "Map average: " << fixed << setprecision(2) << mapAverage << " us\n";

		cout << "Vector average: " << vectorAverage << " us\n";

		cout << "Results match: YES\n";
	}
	cout << "\n========== BENCHMARKS COMPLETE ==========\n";

	return results;
}


// Displays benchmark results in a table.
void Benchmark::displayResults(const vector<BenchmarkResult>& results){
	cout << "\n========== BENCHMARK COMPARISON ==========\n";

	cout << left
		<< setw(15) << "Records"
		<< setw(18) << "Map Avg (us)"
		<< setw(18) << "Vector Avg (us)"
		<< setw(15) << "Faster"
		<< endl;

	cout << string(66, '-') << endl;

	for (const auto& r : results) {

		string faster;

		if (r.mapAverage < r.vectorAverage) {
			faster = "Map";
		}
		else if (r.vectorAverage < r.mapAverage) {
			faster = "Vector";
		}
		else {
			faster = "Equal";
		}

		cout << left << setw(15) << r.recordCount << setw(18) << fixed << setprecision(2) << r.mapAverage << setw(18) << r.vectorAverage << setw(15) << faster << endl;
	}
}

// Saves results to a CSV file.
bool Benchmark::saveResults(const vector<BenchmarkResult>& results, const string& filename) {
	ofstream file(filename);

	if (!file.is_open()) {
		cout << "Could not create benchmark file.\n";
		return false;
	}

	file << "Records,Trials,MapAverage_us,"
		<< "VectorAverage_us,MapMinimum_us,"
		<< "VectorMinimum_us,ResultsMatch\n";

	for (const auto& r : results) {

		file << r.recordCount << ","
			<< r.trials << ","
			<< r.mapAverage << ","
			<< r.vectorAverage << ","
			<< r.mapMinimum << ","
			<< r.vectorMinimum << ","
			<< (r.resultsMatch ? "YES" : "NO")
			<< "\n";
	}

	file.close();

	cout << "\nBenchmark results saved to: " << filename << endl;
	return true;
}