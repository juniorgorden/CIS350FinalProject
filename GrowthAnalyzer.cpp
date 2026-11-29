#include "GrowthAnalyzer.h"

#include <iostream>
#include <set>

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