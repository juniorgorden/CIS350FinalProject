#pragma once

#include "SystemRecord.h"

#include <vector>
#include <map>
#include <utility>
#include <string>

using namespace std;

class GrowthAnalyzer {
public:

    // Approach 1: Map-based
    static map<int, YearStats> StatsUsingMap(const vector<SystemRecord>& records);

    //for benchmark (just in case)
    static vector<pair<int, YearStats>> StatsUsingVector(const vector<SystemRecord>& records);

    // Approach 2: Vector scanning for one year.
    static YearStats statsForYearScan(const vector<SystemRecord>& records,int year);

    // Approach 2: Calculate statistics for all years.
    static map<int, YearStats> StatsUsingScan(const vector<SystemRecord>& records);

    //range query using map, returns the stats for each year from start to end
    static vector<pair<int, YearStats>> rangeWithMap(const map<int, YearStats>& stats, int startYear, int endYear);

    //range query using scan, same process as rangeWithMap but uses a scan of records instead
    static vector<pair<int, YearStats>> rangeWithScan(const vector<SystemRecord>& records, int startYear, int endYear);

    //prints range query under a label with the number of years found, the label tells which method produced it
    static void printRange(const string& label, const vector<pair<int, YearStats>>& results);

    static void printStats(
        const string& label,
        int year,
        const YearStats& stats);

    static void printAllYears(
        const vector<SystemRecord>& records,
        const map<int, YearStats>& stats);
};
