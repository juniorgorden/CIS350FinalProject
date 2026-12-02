#pragma once

#include "SystemRecord.h"
#include "GrowthList.h"

#include <vector>
#include <map>
#include <utility>
#include <string>

using namespace std;

class GrowthAnalyzer {
public:

    // Approach 1: Map-based
    static map<int, YearStats> StatsUsingMap(const vector<SystemRecord>& records);

    // Builds yearly statistics using a linked list.
    static GrowthList StatsUsingList(const vector<SystemRecord>& records);

    // prints the result of a specific year range
    static void printRange(const string& label, const vector<pair<int, YearStats>>& results);

    // Calculates statistics for one specific year.
    static YearStats statsForYear(const vector<SystemRecord>& records, int year);

    // Searches the map for a specific year.
    static const YearStats* searchMap(const map<int, YearStats>& stats, int year);

    // Prints one year's statistics.
    static void printStats(const string& label, int year, const YearStats& stats);

    // Prints the entire map.
    static void displayMap(const map<int, YearStats>& stats);

    // Displays a specific year using both structures.
    static void searchBoth(const map<int, YearStats>& mapStats, const GrowthList& listStats, int year);

    // Displays a map range query.
    static void displayMapRange(const map<int, YearStats>& stats, int startYear, int endYear);


};
