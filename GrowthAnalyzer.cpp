#include "GrowthAnalyzer.h"

#include <iostream>
#include <set>
#include <algorithm> //added so we can use the sort() function

using namespace std;

// APPROACH 1: Map and Set
map<int, YearStats> GrowthAnalyzer::StatsUsingMap(const vector<SystemRecord>& records) {
  
    map<int, YearStats> stats;
    map<int, set<string>> dockedNames;

    for (const SystemRecord& r : records) {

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

// APPROACH 2: Vector scanning
YearStats GrowthAnalyzer::statsForYearScan(const vector<SystemRecord>& records,int year) {

    YearStats result;
    vector<string> dockedNames;

    for (const SystemRecord& r : records) {
        if (r.year == year) {
            if (!r.dockName.empty()) {
                bool found = false;
                for (const string& name : dockedNames) {
                    if (name == r.dockName) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    dockedNames.push_back(r.dockName);
                }
            }
            result.dockless += r.docklessCount;
            result.scooters += r.scooterCount;
        }
    }
    result.docked = static_cast<int>(dockedNames.size());
    return result;
}

// Calculates all years using repeated vector scans.
map<int, YearStats> GrowthAnalyzer::StatsUsingScan(const vector<SystemRecord>& records) {
    set<int> years;

    for (const SystemRecord& r : records) {
        years.insert(r.year);
    }

    map<int, YearStats> stats;

    for (int year : years) {
        stats[year] = statsForYearScan(records, year);
    }

    return stats;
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

// Prints all years using both approaches.
void GrowthAnalyzer::printAllYears(const vector<SystemRecord>& records,const map<int, YearStats>& stats) {

    cout << "\n========== YEARLY DEPLOYMENT ==========\n";

    for (const auto& entry : stats) {

        int year = entry.first;

        printStats("Map:", year, entry.second);

        YearStats scanResult = statsForYearScan(records, year);

        printStats("Scan:", year, scanResult);

        cout << endl;
    }
}

vector<pair<int, YearStats>> GrowthAnalyzer::rangeWithMap(const map<int, YearStats>& stats, int startYear, int endYear) {

    vector<pair<int, YearStats>> results; //the list being returned

    auto it = stats.lower_bound(startYear); //goes to first year greater than or equal to startYear

    while (it != stats.end() && it->first <= endYear) { // keep looping until the map ends or until endYear is passed
        results.push_back(make_pair(it->first, it->second)); // save the year first and stats second
        it++; //increment to next year in the map
    }
    return results; //returns the list after loop ends
}

vector<pair<int, YearStats>> GrowthAnalyzer::rangeWithScan(const vector<SystemRecord>& records, int startYear, int endYear) {

    vector<pair<int, YearStats>> results; // the list that is being returned

    for (int year = startYear; year <= endYear; year++) { // goes through every year in the range one at a time 

        YearStats s = statsForYearScan(records, year); //scans all records to find this year's stats

        if (s.total() > 0) { // if loop purpose is to check only years that have data and if they do, it saves the year first then the stats second
            results.push_back(make_pair(year, s));
        }
    }
    return results; // returns the list after loop ends
}

void GrowthAnalyzer::printRange(const string& label, const vector<pair<int, YearStats>>& results) {

    cout << label << " (" << results.size() << " years)" << endl; // prints the header and how many years are found
    for (const auto& entry : results) { //loop goes through all year and stats pairs and prints the year first and the stats second, 
        printStats(" ", entry.first, entry.second); // first represents year, second represents stats, just a reminder when reading the code
    }
}

vector<pair<int, YearStats>> GrowthAnalyzer::StatsUsingVector(const vector<SystemRecord>& records) {

    vector<int> years; //holds each different year once only

    for (const SystemRecord& r : records) {

        bool found = false;

        for (int y : years) { // check the years collected so far, if the record's year is in the list change found from false to true then stop checking for that year
            if (y == r.year) {
                found = true;
                break;
            }
        }
        if (!found) { // if the year was not found in the list add it
            years.push_back(r.year);
        }
    }
    sort(years.begin(), years.end()); // sort in order from smallest year to largest

    vector<pair<int, YearStats>> results; // the list being returned

    for (int year : years) { // go through each year in order, scan all the recirds for this year's stats then store the year first and stats second
        YearStats s = statsForYearScan(records, year);
        results.push_back(make_pair(year, s)); 
    }
    return results; // returns the finished list
}
