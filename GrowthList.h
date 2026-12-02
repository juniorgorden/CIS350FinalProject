#pragma once

#include "SystemRecord.h"
#include <vector>
#include <utility>

using namespace std;

class GrowthList {
private:

    struct Year {
        int year;
        YearStats stats;

        Year* nextYear = nullptr;
        Year* lastYear = nullptr;

        Year(int y, const YearStats& s) : year(y), stats(s) {
        }
    };

    Year* head = nullptr;
    Year* tail = nullptr;

    

public:

    //makes return by value initalizaition reliable 
    //and add move opertations to class
    GrowthList(GrowthList&& other) noexcept;

    GrowthList& operator=(GrowthList&& other) noexcept;

    GrowthList() = default;

    // Prevent accidental copying of owned nodes.
    GrowthList(const GrowthList&) = delete;
    GrowthList& operator=(const GrowthList&) = delete;

    void addYear(int year, const YearStats& stats);

    const YearStats* searchYear(int year) const;

    void display() const;

    int getSize() const;

    vector<pair<int, YearStats>> toVector() const; // purpose is to convert the linked list into a temporary vector so the benchmark tests run faster

    void clear(); // deletes all nodes in the linked list

    void displayRange(int startYear, int endYear) const;

    ~GrowthList();
};
