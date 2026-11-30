#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map> // helps match year to stats with a lookup table
#include <chrono> // to analyze time of data structures used

#include "SystemRecord.h"
#include "DatasetManager.h"
#include "GrowthAnalyzer.h"
#include "GrowthList.h"
#include "Benchmark.h"

using namespace std;
using namespace chrono;

int main() {

	// Load dataset

	DatasetManager dataset;

	if (!dataset.loadRecords("data/bikeshare.csv")) {
		return 1;
	}
	cout << "Loaded " << dataset.getRecordCount() << " records." << endl;

	//Map based anaylsis

	auto startMap = steady_clock::now();

	map<int, YearStats> mapStats = GrowthAnalyzer::StatsUsingMap(dataset.getRecords());

	auto endMap = steady_clock::now();

	//Vector scanning analysis 

	auto startScan = steady_clock::now();

	map<int, YearStats> scanStats = GrowthAnalyzer::StatsUsingScan(dataset.getRecords());

	auto endScan = steady_clock::now();

	// Display yearly stats

	cout << "\n========== MAP RESULTS ==========\n";

	for (const auto& entry : mapStats) {

		GrowthAnalyzer::printStats("Map:", entry.first, entry.second);
	}

	cout << "\n========== SCAN RESULTS ==========\n";

	for (const auto& entry : scanStats) {

		GrowthAnalyzer::printStats("Scan:", entry.first, entry.second);
	}

	// Linked list 


	GrowthList growthList;

	for (const auto& entry : mapStats) {

		growthList.addYear(entry.first,entry.second);
	}

	growthList.display();


	// Preformance Comparision 


	auto mapTime = duration_cast<microseconds>(endMap - startMap);

	auto scanTime =duration_cast<microseconds>(endScan - startScan);

	cout << "\n========== PERFORMANCE ==========\n";

	cout << "Map aggregation: "<< mapTime.count() << " microseconds" << endl;

	cout << "Vector scanning: " << scanTime.count() << " microseconds" << endl;

	//Search example 

	cout << "\n========== SEARCH EXAMPLE ==========\n";

	const SystemRecord* result = dataset.searchRecord("New York, NY", 2020);

	if (result != nullptr) {

		cout << "City: " << result->cityState << endl;
		cout << "Year: " << result->year << endl;
		cout << "Scooters: " << result->scooterCount << endl;
	}
	else {
		cout << "Record not found." << endl;
	}

	//range query, stats for all  years in the dataset using map and scan methods

	cout << "\n========== RANGE QUERY ==========\n";

	int startYear = 2015; // first year in the dataset
	int endYear = 2026; //last year in the dataset

	cout << "Range: " << startYear << " to " << endYear << endl;

	//method 1 using map
	GrowthAnalyzer::printRange("Map:", GrowthAnalyzer::rangeWithMap(mapStats, startYear, endYear));

	//method 2 using scan
	GrowthAnalyzer::printRange("Scan:", GrowthAnalyzer::rangeWithScan(dataset.getRecords(), startYear, endYear));


	cout << "\n========== PERFORMANCE BENCHMARK ==========\n";

	// Run benchmarks using the original dataset.
	// Larger test sizes are created using synthetic repetitions.

	vector<BenchmarkResult> benchmarkResults = Benchmark::runBenchmarks(dataset.getRecords());

	// Display results in the console.
	Benchmark::displayResults(benchmarkResults);

	// Export results to CSV.
	Benchmark::saveResults(benchmarkResults,"BenchmarkResults.csv");
	
	// Insert example where a new test record is added to see how the oputputs are affected

	cout << "\n========== INSERT EXAMPLE ==========\n";  //after finishing this I noticed that we had an insertion function done, will revisit this tomorrow

	SystemRecord insertTest;
	insertTest.city = "Dearborn";
	insertTest.state = "Dearbornia";
	insertTest.cityState = "Dearborn, Dearbornia";
	insertTest.year = 2026;
	insertTest.scooterCount = 3;
	insertTest.docklessCount = 8;
	dataset.insertRecord(insertTest); //adds to list of records

	GrowthAnalyzer::printStats("Map of old record:", 2026, mapStats[2026]); //map of old map showing record number before the insertion

	GrowthAnalyzer::printStats("Scan of new record:", 2026, GrowthAnalyzer::statsForYearScan(dataset.getRecords(), 2026)); //scan reads the current records, new record is accounted for

	mapStats = GrowthAnalyzer::StatsUsingMap(dataset.getRecords()); //rebuild the map so that the updated record is accounted for
	GrowthAnalyzer::printStats("Map of updated record:", 2026, mapStats[2026]);
	
	return 0;
}
