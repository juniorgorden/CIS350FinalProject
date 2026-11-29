#pragma once

#include "SystemRecord.h"

#include <vector>
#include <map>
#include <string>

using namespace std;

class GrowthAnalyzer {
public:

    // Approach 1: Map-based
    static map<int, YearStats> StatsUsingMap(const vector<SystemRecord>& records);

    // Approach 2: Vector scanning for one year.
    static YearStats statsForYearScan(const vector<SystemRecord>& records,int year);

    // Approach 2: Calculate statistics for all years.
    static map<int, YearStats> StatsUsingScan(const vector<SystemRecord>& records);

    static void printStats(
        const string& label,
        int year,
        const YearStats& stats);

    static void printAllYears(
        const vector<SystemRecord>& records,
        const map<int, YearStats>& stats);
};