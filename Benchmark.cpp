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

// Checks whether both structures contain identical entries.
bool Benchmark::resultsAreEqual(
	const map<int, YearStats>& mapStats,
	const GrowthList& listStats) {

	if (mapStats.size() !=
		static_cast<size_t>(listStats.getSize())) {

		return false;
	}

	for (const auto& entry : mapStats) {

		const YearStats* listResult =
			listStats.searchYear(entry.first);

		if (listResult == nullptr) {
			return false;
		}
		if (entry.second.docked != listResult->docked ||
			entry.second.dockless != listResult->dockless ||
			entry.second.scooters != listResult->scooters) {

			return false;
		}
	}
	//if they can make it through all prevous if statements then the only
	//remaing answer must be true 
	return true;
}
// Runs the benchmarks.
vector<BenchmarkResult> Benchmark::runBenchmarks(const vector<SystemRecord>& records,const vector<int>& inputSizes,int trials) {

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
		vector<double> listTimes;

		mapTimes.reserve(trials);
		listTimes.reserve(trials);

		bool allResultsMatch = true;

		for (int t = 0; t < trials; t++) {

			map<int, YearStats> mapResult;
			GrowthList listResult;

			double mapTime;
			double listTime;

			// Alternate execution order.
			//reduces bias 
			if (t % 2 == 0) {
				auto startMap = steady_clock::now();
				for (const auto& entry : testData) {mapResult.insert(entry);}

				auto endMap = steady_clock::now();

				mapTime =duration<double, micro>(endMap - startMap).count();

				auto startList = steady_clock::now();

				for (const auto& entry : testData) {listResult.addYear(entry.first, entry.second);}

				auto endList = steady_clock::now();

				listTime =duration<double, micro>(endList - startList).count();
			}
			else {

				auto startList = steady_clock::now();

				for (const auto& entry : testData) {listResult.addYear(entry.first, entry.second);
				}
				auto endList = steady_clock::now();

				listTime =duration<double, micro>(endList - startList).count();

				auto startMap = steady_clock::now();

				for (const auto& entry : testData) {mapResult.insert(entry);}

				auto endMap = steady_clock::now();

				mapTime =duration<double, micro>(endMap - startMap).count();}

			mapTimes.push_back(mapTime);
			listTimes.push_back(listTime);

			// Correctness check outside timing.
			if (!resultsAreEqual(mapResult, listResult)) {
				allResultsMatch = false;
				break;
			}
		}
		if (!allResultsMatch) {
			cout << "ERROR: Results do not match.\n";
			continue;
		}

		double mapAverage = accumulate(mapTimes.begin(), mapTimes.end(), 0.0) / mapTimes.size();

		double listAverage = accumulate(listTimes.begin(), listTimes.end(), 0.0) / listTimes.size();

		double mapMinimum = *min_element(mapTimes.begin(), mapTimes.end());

		double listMinimum = *min_element(listTimes.begin(), listTimes.end());

		BenchmarkResult result;

		result.recordCount = size;
		result.trials = static_cast<int>(mapTimes.size());

		result.mapAverage = mapAverage;
		result.listAverage = listAverage;

		result.mapMinimum = mapMinimum;
		result.listMinimum = listMinimum;

		result.resultsMatch = true;

		results.push_back(result);

		cout << fixed << setprecision(2);

		cout << "Map average: "<< mapAverage << " us\n";

		cout << "Linked List average: "<< listAverage << " us\n";

		cout << "Results match: YES\n";

		// Display both structures for small test sizes.
		// Large structures are summarized to avoid excessive output.
		if (size <= 1000) {

			displayMap(mapResult);

			listResult.display();
		}
		else {
			cout << "Map entries: "<< mapResult.size() << endl;

			cout << "Linked list entries: "<< listResult.getSize() << endl;
		}
	}
	cout << "\n========== BENCHMARKS COMPLETE ==========\n";

	return results;
}

// Displays benchmark comparison.
void Benchmark::displayResults(
	const vector<BenchmarkResult>& results) {

	cout << "\n========== BENCHMARK COMPARISON ==========\n";

	cout << left
		<< setw(15) << "Entries"
		<< setw(18) << "Map Avg (us)"
		<< setw(18) << "List Avg (us)"
		<< setw(15) << "Faster"
		<< endl;

	cout << string(66, '-') << endl;

	for (const auto& r : results) {

		string faster;

		if (r.mapAverage < r.listAverage) {faster = "Map";}
		else if (r.listAverage < r.mapAverage) {faster = "List";}
		else {faster = "Equal";}

		cout << left
			<< setw(15) << r.recordCount
			<< setw(18) << fixed << setprecision(2)
			<< r.mapAverage
			<< setw(18) << r.listAverage
			<< setw(15) << faster
			<< endl;
	}
}

// Saves benchmark data to CSV.
bool Benchmark::saveResults(const vector<BenchmarkResult>& results,const string& filename) {

	ofstream file(filename);

	if (!file.is_open()) {
		cout << "Could not create benchmark file.\n";
		return false;
	}

	file << "Entries,Trials,MapAverage_us,"<< "ListAverage_us,MapMinimum_us,"<< "ListMinimum_us,ResultsMatch\n";

	for (const auto& r : results) {

		file << r.recordCount << ","
			<< r.trials << ","
			<< r.mapAverage << ","
			<< r.listAverage << ","
			<< r.mapMinimum << ","
			<< r.listMinimum << ","
			<< (r.resultsMatch ? "YES" : "NO")
			<< "\n";
	}
	file.close();
	cout << "Benchmark results saved to: "<< filename << endl;
	return true;
}