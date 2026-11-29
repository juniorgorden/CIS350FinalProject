#pragma once

#include "SystemRecord.h"

using namespace std;

class GrowthList {
private:

    struct Year {
        int year;
        YearStats stats;

        Year* nextYear = nullptr;
        Year* lastYear = nullptr;

        Year(int y, YearStats s): year(y), stats(s) {
        }
    };

    Year* head = nullptr;
    Year* tail = nullptr;

public:

    GrowthList() = default;

    // Prevent accidental copying of owned nodes.
    GrowthList(const GrowthList&) = delete;
    GrowthList& operator=(const GrowthList&) = delete;

    void addYear(int year, const YearStats& stats);

    void display() const;

    ~GrowthList();
};