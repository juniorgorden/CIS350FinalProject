#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <limits>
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

	DatasetManager manager;

	string filename = "Data/bikeshare.csv";

	cout << "========================================\n";
	cout << "   USDOT BIKESHARE AND E-SCOOTER ANALYSIS\n";
	cout << "========================================\n";

	// Load the dataset.
	if (!manager.loadRecords(filename)) {

		cout << "Dataset could not be loaded.\n";
		cout << "Check that bikeshare.csv exists in the Data folder.\n";

		return 1;
	}

	cout << "\nDataset successfully loaded.\n";

	cout << "Records loaded: " << manager.getRecordCount() << endl;

	// Initialize the map.
	map<int, YearStats> mapStats = GrowthAnalyzer::StatsUsingMap(manager.getRecords());

	// Initialize the linked list using the original function.
	GrowthList listStats = GrowthAnalyzer::StatsUsingList(manager.getRecords());

	cout << "Map years: " << mapStats.size() << endl;

	cout << "Linked list years: " << listStats.getSize() << endl;

	int choice = 0;

	do {

		cout << "\n========== MAIN MENU ==========\n";

		cout << "1. Display Map\n";
		cout << "2. Display Linked List\n";
		cout << "3. Search for a Year\n";
		cout << "4. Search a Year Range\n";
		cout << "5. Insert a Record\n";
		cout << "6. Update Scooter Count\n";
		cout << "7. Run Benchmarks\n";
		cout << "8. Exit\n";

		cout << "\nEnter choice: ";

		if (!(cin >> choice)) {

			cin.clear();

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid input. Enter a number.\n";

			continue;
		}
		switch (choice) {

			// Display map.
		case 1: {
			GrowthAnalyzer::displayMap(mapStats);

			break;
		}

			  // Display linked list.
		case 2: {
			listStats.display();

			break;
		}
			  // Search for a specific year.
		case 3: {
			int year;

			cout << "Enter the year to search: ";

			if (!(cin >> year)) {
				cin.clear();

				cin.ignore(numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid year.\n";

				break;
			}

			GrowthAnalyzer::searchBoth(mapStats, listStats, year);

			break;
		}

			  // Search a range of years.
		case 4: {

			int startYear;
			int endYear;

			cout << "Enter starting year: ";

			if (!(cin >> startYear)) {

				cin.clear();

				cin.ignore(
					numeric_limits<streamsize>::max(), '\n');

				cout << "Invalid year.\n";

				break;
			}
			cout << "Enter ending year: ";

			if (!(cin >> endYear)) {

				cin.clear();
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				cout << "Invalid year.\n";
				break;
			}
			GrowthAnalyzer::displayMapRange(mapStats, startYear, endYear);

			listStats.displayRange(startYear, endYear);

			break;
		}
			  // Insert a new record.
		case 5: {

			SystemRecord r;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Enter city: "; getline(cin, r.city);

			cout << "Enter state: "; getline(cin, r.state);

			r.cityState = r.city + ", " + r.state;

			cout << "Enter year: "; cin >> r.year;

			cout << "Enter docked count: "; cin >> r.dockCount;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Enter docked system name: "; getline(cin, r.dockName);

			cout << "Enter dockless count: "; cin >> r.docklessCount;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Enter dockless system name: "; getline(cin, r.docklessName);

			cout << "Enter scooter count: "; cin >> r.scooterCount;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Enter scooter system name: ";
			getline(cin, r.scooterName);

			manager.insertRecord(r);

			// Rebuild both structures.
			mapStats = GrowthAnalyzer::StatsUsingMap(manager.getRecords());

			listStats = GrowthAnalyzer::StatsUsingList(manager.getRecords());

			cout << "Analysis structures updated.\n";

			break;
		}
			  // Update scooter count.
		case 6: {

			string cityState;
			int year;
			int newCount;

			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Enter city and state (Ex: Dearborn, MI): ";
			getline(cin, cityState);

			cout << "Enter year: ";
			cin >> year;

			cout << "Enter new scooter count: ";
			cin >> newCount;

			if (manager.updateRecord(cityState, year, newCount)) {

				cout << "Record updated successfully.\n";

				// Rebuild both structures.
				mapStats = GrowthAnalyzer::StatsUsingMap(manager.getRecords());

				listStats = GrowthAnalyzer::StatsUsingList(manager.getRecords());

			}
			else {

				cout << "Record not found or invalid count.\n";
			}

			break;
		}
			  // Run benchmarks.
		case 7: {

			vector<int> sizes = {
				1000,
				5000,
				10000,
				50000,
				100000
			};

			vector<BenchmarkResult> results = Benchmark::runBenchmarks(manager.getRecords(), sizes, 15);

			Benchmark::displayResults(results);

			Benchmark::saveResults(results, "benchmark_results.csv");

			break;
		}

			  // Exit.
		case 8: {
			cout << "Exiting application.\n";

			break;
		}

		default: {

			cout << "Invalid menu selection.\n";

			break;
		}

		}

	} while (choice != 8);

	return 0;
}
