#include "GrowthAnalyzer.h"

#include <iostream>
#include <set>
#include <algorithm> //added so we can use the sort() function

using namespace std;

// APPROACH 1: Map and Set
//The year is the key
map<int, YearStats> GrowthAnalyzer::StatsUsingMap(const vector<SystemRecord>& records) {
  
    map<int, YearStats> stats;
    map<int, set<string>> dockedNames;

    for (const SystemRecord& r : records) {

        if (r.year <= 0) {
            continue;
        }

        if (!r.dockName.empty()) {
            dockedNames[r.year].insert(r.dockName);
        }

        stats[r.year].dockless += r.docklessCount;
        stats[r.year].scooters += r.scooterCount;
    }

    for (const auto& entry : dockedNames) {

        stats[entry.first].docked =
            static_cast<int>(entry.second.size());
    }

    return stats;
}

// APPROACH 2: Linked-list-based aggregation.

GrowthList GrowthAnalyzer::StatsUsingList(const vector<SystemRecord>& records) {

    map<int, set<string>> dockedNames;
    map<int, YearStats> temporaryStats;

    for (const SystemRecord& r : records) {

        if (r.year <= 0) {
            continue;
        }

        if (!r.dockName.empty()) {
            dockedNames[r.year].insert(r.dockName);
        }

        temporaryStats[r.year].dockless += r.docklessCount;
        temporaryStats[r.year].scooters += r.scooterCount;
    }

    for (const auto& entry : dockedNames) {

        temporaryStats[entry.first].docked =
            static_cast<int>(entry.second.size());
    }

    GrowthList list;

    for (const auto& entry : temporaryStats) {

        list.addYear(entry.first, entry.second);
    }

    return list;
}

// Calculates statistics for one year from raw records.
YearStats GrowthAnalyzer::statsForYear(const vector<SystemRecord>& records,int year) {

    YearStats result;

    set<string> dockedNames;

    for (const SystemRecord& r : records) {

        if (r.year == year) {

            if (!r.dockName.empty()) {
                dockedNames.insert(r.dockName);
            }

            result.dockless += r.docklessCount;
            result.scooters += r.scooterCount;
        }
    }
    result.docked = static_cast<int>(dockedNames.size());
    return result;
}

// Searches the map.
const YearStats* GrowthAnalyzer::searchMap(const map<int, YearStats>& stats,int year) {

    auto it = stats.find(year);

    if (it == stats.end()) {
        return nullptr;
    }

    return &it->second;
}


// Prints statistics for one year.
void GrowthAnalyzer::printStats(const string& label,int year,const YearStats& s) {
   
    cout << label << " " << year
        << " | Docked: " << s.docked
        << " | Dockless: " << s.dockless
        << " | Scooters: " << s.scooters
        << " | Total: " << s.total()
        << endl;
}



// Displays all map entries.
void GrowthAnalyzer::displayMap(
    const map<int, YearStats>& stats) {

    cout << "\n========== MAP DEPLOYMENT ==========\n";

    if (stats.empty()) {
        cout << "Map is empty.\n";
        return;
    }

    for (const auto& entry : stats) {

        printStats("Map:", entry.first, entry.second);
    }
}

// Searches both structures for the requested year.
void GrowthAnalyzer::searchBoth(const map<int, YearStats>& mapStats,const GrowthList& listStats,int year) {

    cout << "\n========== YEAR SEARCH ==========\n";

    const YearStats* mapResult = searchMap(mapStats, year);

    const YearStats* listResult = listStats.searchYear(year);

    if (mapResult == nullptr) {
        cout << "Year not found in map.\n";
    }
    else {
        printStats("Map:", year, *mapResult);
    }

    if (listResult == nullptr) {
        cout << "Year not found in linked list.\n";
    }
    else {
        printStats("Linked List:", year, *listResult);
    }

    if (mapResult != nullptr && listResult != nullptr) {

        bool match =
            mapResult->docked == listResult->docked &&
            mapResult->dockless == listResult->dockless &&
            mapResult->scooters == listResult->scooters;

        cout << "Results match: " << (match ? "YES" : "NO") << endl;
    }
}

//// Prints all years using both approaches.
//void GrowthAnalyzer::printAllYears(const vector<SystemRecord>& records,const map<int, YearStats>& stats) {
//
//    cout << "\n========== YEARLY DEPLOYMENT ==========\n";
//
//    for (const auto& entry : stats) {
//
//        int year = entry.first;
//
//        printStats("Map:", year, entry.second);
//
//        YearStats scanResult = statsForYearScan(records, year);
//
//        printStats("Scan:", year, scanResult);
//
//        cout << endl;
//    }
//}

// Map range query.
void GrowthAnalyzer::displayMapRange(const map<int, YearStats>& stats,int startYear,int endYear) {

    cout << "\n========== MAP RANGE QUERY ==========\n";

    if (startYear > endYear) {
        cout << "Invalid year range.\n";
        return;
    }
    auto it = stats.lower_bound(startYear);
    bool found = false;
    while (it != stats.end() && it->first <= endYear) {
        printStats("Map:", it->first, it->second);
        found = true;
        ++it;
    }
    if (!found) {
        cout << "No years found in this range.\n";
    }
}



void GrowthAnalyzer::printRange(const string& label, const vector<pair<int, YearStats>>& results) {

    cout << label << " (" << results.size() << " years)" << endl; // prints the header and how many years are found
    for (const auto& entry : results) { //loop goes through all year and stats pairs and prints the year first and the stats second, 
        printStats(" ", entry.first, entry.second); // first represents year, second represents stats, just a reminder when reading the code
    }
}

//vector<pair<int, YearStats>> GrowthAnalyzer::StatsUsingVector(const vector<SystemRecord>& records) {
//
//    vector<int> years; //holds each different year once only
//
//    for (const SystemRecord& r : records) {
//
//        bool found = false;
//
//        for (int y : years) { // check the years collected so far, if the record's year is in the list change found from false to true then stop checking for that year
//            if (y == r.year) {
//                found = true;
//                break;
//            }
//        }
//        if (!found) { // if the year was not found in the list add it
//            years.push_back(r.year);
//        }
//    }
//    sort(years.begin(), years.end()); // sort in order from smallest year to largest
//
//    vector<pair<int, YearStats>> results; // the list being returned
//
//    for (int year : years) { // go through each year in order, scan all the recirds for this year's stats then store the year first and stats second
//        YearStats s = statsForYearScan(records, year);
//        results.push_back(make_pair(year, s)); 
//    }
//    return results; // returns the finished list
//}
