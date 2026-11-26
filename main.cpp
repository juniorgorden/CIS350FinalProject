#include <iostream>
using namespace std;

class Year {
    private:
    int year = 0;
    int totalStations = 0;
    int newStations = 0;
    Year* nextYear = nullptr;
    Year* lastYear = nullptr;

public:
    //Constructor
    Year(int anyYear, int stations, int newCount) : year(anyYear), totalStations(stations), newStations(newCount) {}

    int getYear() {
        return year;
    }
    int getStations() {
        return totalStations;
    }
    int getNewStations() {
        return newStations;
    }
    int getExistingStations() {
        return totalStations - newStations;
    }

    Year* getNextYear() {
        return nextYear;
    }
    Year* getLastYear() {
        return lastYear;
    }
};
