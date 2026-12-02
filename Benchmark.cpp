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


// Creates fake yearly statistics
// These are benchmark records, not real historical data.

vector<pair<int, YearStats>> Benchmark::createTestData(int targetSize) {

	vector<pair<int, YearStats>> data;

	if (targetSize <= 0) {
		return data;
	}

	//pre allocates memory size of target size
	data.reserve(targetSize);

	for (int i = 0; i < targetSize; i++) {

		YearStats stats;

		stats.docked = (i % 100) + 1;
		stats.dockless = (i % 500) + 10;
		stats.scooters = (i % 300) + 5;

		int year = 1000 + i;

		data.push_back({ year, stats });
	}

	return data;
}

//build the map and retrn its time in microseconds
double Benchmark::timeMapBuild(const vector<pair<int, YearStats>>& data, map<int, YearStats>& result) {
	auto start = high_resolution_clock::now();
	for (const auto& entry : data) {
		result.insert(entry);
	}
	auto end = high_resolution_clock::now();
	return duration<double, micro>(end - start).count();
}

//Initial code for lines 59-80 was working identically to the current code; the issue is that the code would take about 5-10 minutes to print the output
//and so the use of outside Google sources to help keep the function working the same but with a faster time complexity was used, for the sake
//of presentation time in class, our code otherwise would have taken too long to run and demonstrate during presentation, which would harm us more
// build the vector and return its tme in microseconds
double Benchmark::timeVectorBuild(const vector<pair<int, YearStats>>& data, vector<pair<int, YearStats>>& result) {
	auto start = high_resolution_clock::now();
	result.reserve(data.size());
	for (const auto& entry : data) {
		result.push_back(entry);
	}
	sort(result.begin(), result.end(), [](const pair<int, YearStats>& a, const pair<int, YearStats>& b) {
		return a.first < b.first;
		});
	auto end = high_resolution_clock::now();
	return duration<double, micro>(end - start).count();
}

// build the linked list and return its time in mictroseconds
double Benchmark::timeListBuild(const vector<pair<int, YearStats>>& data, GrowthList& result) {
	auto start = high_resolution_clock::now();
	for (const auto& entry : data) {
		result.addYear(entry.first, entry.second);
	}
	auto end = high_resolution_clock::now();
	return duration<double, micro>(end - start).count();
}

// Displays map entries.
void Benchmark::displayMap(
	const map<int, YearStats>& stats) {

	cout << "\n========== BENCHMARK MAP ==========\n";

	for (const auto& entry : stats) {

		cout << "Year: " << entry.first
			<< " | Docked: " << entry.second.docked
			<< " | Dockless: " << entry.second.dockless
			<< " | Scooters: " << entry.second.scooters
			<< " | Total: " << entry.second.total()
			<< endl;
	}
}

// Checks map and lists structures contain identical entries.
bool Benchmark::resultsAreEqual(const map<int, YearStats>& mapStats,const GrowthList& listStats) {

	vector<pair<int, YearStats>> listValues = listStats.toVector();
	if (mapStats.size() != listValues.size()) {

		return false;
	}

	auto mapIt = mapStats.begin();

	for (const auto& entry : listValues) { 
		if (mapIt->first != entry.first || //compares the years
			mapIt->second.docked != entry.second.docked || // compares the docked counts
			mapIt->second.dockless != entry.second.dockless || // compared the dockless counts
			mapIt->second.scooters != entry.second.scooters) { // compares the scooter counts

			return false; //returns false if any values are different
		}
		++mapIt; // go to next map entry to compare its data
	}
	

	//if every entry is the same and both structures contain the same results
	return true;
}

// checks whether map and vector structures contain identical entries
bool Benchmark::resultsAreEqual(const map<int, YearStats>& mapStats, const vector<pair<int, YearStats>>& vectorStats) {

	if (mapStats.size() != vectorStats.size()) {

		return false;
	}

	auto mapIt = mapStats.begin();

	for (const auto& entry : vectorStats) { //goes through all entries of the vector 
		if (mapIt->first != entry.first || //compares the years
			mapIt->second.docked != entry.second.docked || // compares the docked counts
			mapIt->second.dockless != entry.second.dockless || // compared the dockless counts
			mapIt->second.scooters != entry.second.scooters) { // compares the scooter counts

			return false; //returns false if any values are different
		}
		++mapIt; // go to next map entry to compare its data
	}

	//if every entry is the same and both structures contain the same results
	return true;
	}


// Runs the benchmarks.
vector<BenchmarkResult> Benchmark::runBenchmarks(const vector<SystemRecord>& records, const vector<int>& inputSizes, int trials) {

	vector<BenchmarkResult> results;

	if (records.empty()) {
		cout << "Cannot benchmark: dataset is empty.\n";
		return results;
	}

	if (trials <= 0) {
		cout << "Trials must be positive.\n";
		return results;
	}

	cout << "\n========== STARTING BENCHMARKS ==========\n";

	cout << "Trials: " << trials << endl;
	cout << "Timing: microseconds\n";

	for (int size : inputSizes) {

		if (size <= 0) {
			continue;
		}

		cout << "\nTesting " << size
			<< " unique entries...\n";

		// Generate data outside timed sections.
		auto testData = createTestData(size);

		vector<double> mapTimes;
		vector<double> vectorTimes;
		vector<double> listTimes;

		mapTimes.reserve(trials);
		vectorTimes.reserve(trials);
		listTimes.reserve(trials);

		bool allResultsMatch = true;

		for (int t = 0; t < trials; t++) {

			map<int, YearStats> mapResult;
			vector<pair<int, YearStats>> vectorResult;
			GrowthList listResult;

			double mapTime;
			double vectorTime;
			double listTime;

			// Alternate execution order.
			//reduces bias 

			int order = t % 3;

			if (order == 0) { // map then vector then list
				mapTime = timeMapBuild(testData, mapResult);
				vectorTime = timeVectorBuild(testData, vectorResult);
				listTime = timeListBuild(testData, listResult);
			}
			else if (order == 1) { //vector then list then map
				vectorTime = timeVectorBuild(testData, vectorResult);
				listTime = timeListBuild(testData, listResult);
				mapTime = timeMapBuild(testData, mapResult);
			}
			else { //list then map then vector
				listTime = timeListBuild(testData, listResult);
				mapTime = timeMapBuild(testData, mapResult);
				vectorTime = timeVectorBuild(testData, vectorResult);
			}

			mapTimes.push_back(mapTime);
			vectorTimes.push_back(vectorTime);
			listTimes.push_back(listTime);

			// Correctness check outside timing.
			if (!resultsAreEqual(mapResult, listResult) || !resultsAreEqual(mapResult, vectorResult)) {
				allResultsMatch = false;
				break;
			}
		}
		if (!allResultsMatch) {
			cout << "ERROR: Results do not match.\n";
			continue;
		}
		

		double mapAverage = accumulate(mapTimes.begin(), mapTimes.end(), 0.0) / mapTimes.size();

		double vectorAverage = accumulate(vectorTimes.begin(), vectorTimes.end(), 0.0) / vectorTimes.size();

		double listAverage = accumulate(listTimes.begin(), listTimes.end(), 0.0) / listTimes.size();

		double mapMinimum = *min_element(mapTimes.begin(), mapTimes.end());

		double vectorMinimum = *min_element(vectorTimes.begin(), vectorTimes.end());

		double listMinimum = *min_element(listTimes.begin(), listTimes.end());

		BenchmarkResult result;

		result.recordCount = size;
		result.trials = static_cast<int>(mapTimes.size());

		result.mapAverage = mapAverage;
		result.vectorAverage = vectorAverage;
		result.listAverage = listAverage;

		result.mapMinimum = mapMinimum;
		result.vectorMinimum = vectorMinimum;
		result.listMinimum = listMinimum;

		result.resultsMatch = true;

		results.push_back(result);

		cout << fixed << setprecision(2);

		cout << "Map average: " << mapAverage << " us\n";

		cout << "Vector average: " << vectorAverage << " us\n";

		cout << "Linked List average: " << listAverage << " us\n";

		cout << "Results match: YES\n";

	}
	cout << "\n========== BENCHMARKS COMPLETE ==========\n";

	return results;
}

// Displays benchmark comparison.
void Benchmark::displayResults(const vector<BenchmarkResult>& results) {

	cout << "\n========== BENCHMARK COMPARISON ==========\n";

	cout << left
		<< setw(15) << "Entries"
		<< setw(18) << "Map Avg (us)"
		<< setw(18) << "Vector Avg (us)"
		<< setw(18) << "List Avg (us)"
		<< setw(15) << "Faster"
		<< endl;

	cout << string(66, '-') << endl;

	for (const auto& r : results) {

		string faster;

		if (r.mapAverage < r.listAverage && r.mapAverage < r.vectorAverage) { faster = "Map"; }
		else if (r.vectorAverage < r.mapAverage && r.vectorAverage < r.listAverage) { faster = "Vector"; }
		else if (r.listAverage < r.mapAverage && r.listAverage < r.vectorAverage) { faster = "List"; }
		else { faster = "Equal"; }

		cout << left
			<< setw(15) << r.recordCount
			<< setw(18) << fixed << setprecision(2)
			<< r.mapAverage
			<< setw(18) << r.vectorAverage
			<< setw(18) << r.listAverage
			<< setw(15) << faster
			<< endl;
	}
}

// Saves benchmark data to CSV.
bool Benchmark::saveResults(const vector<BenchmarkResult>& results, const string& filename) {

	ofstream file(filename);

	if (!file.is_open()) {
		cout << "Could not create benchmark file.\n";
		return false;
	}

	file << "Entries,Trials,MapAverage_us,VectorAverage_us,ListAverage_us," << "MapMinimum_us,VectorMinimum_us,ListMinimum_us,ResultsMatch\n";

	for (const auto& r : results) {

		file << r.recordCount << ","
			<< r.trials << ","
			<< r.mapAverage << ","
			<< r.vectorAverage << ","
			<< r.listAverage << ","
			<< r.mapMinimum << ","
			<< r.vectorMinimum << ","
			<< r.listMinimum << ","
			<< (r.resultsMatch ? "YES" : "NO")
			<< "\n";
	}
	file.close();
	cout << "Benchmark results saved to: " << filename << endl;
	return true;
}
