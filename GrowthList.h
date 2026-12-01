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

        Year(int y, const YearStats& s): year(y), stats(s) {
        }
    };

    Year* head = nullptr;
    Year* tail = nullptr;

    //makes return by value initalizaition reliable 
    //and add move opertations to class
    GrowthList(GrowthList&& other) noexcept;

    GrowthList& operator=(GrowthList&& other) noexcept;

public:

    GrowthList() = default;

    // Prevent accidental copying of owned nodes.
    GrowthList(const GrowthList&) = delete;
    GrowthList& operator=(const GrowthList&) = delete;

    void addYear(int year, const YearStats& stats);

    const YearStats* searchYear(int year) const;

    void display() const;

    int getSize() const;
    
    void displayRange(int startYear, int endYear) const;

    ~GrowthList();
};