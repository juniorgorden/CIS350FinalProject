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


	return 0;
}