#pragma once

#include <string>

using namespace std;


struct SystemRecord {
    string city;
    string state;
    string cityState;
    int year = 0;

    int dockCount = 0;
    string dockName;

    int docklessCount = 0;
    string docklessName;

    int scooterCount = 0;
    string scooterName;
};

struct CityStats {

    int docked = 0;
    int dockless = 0;
    int scooters = 0;
    int records = 0;

    int total() const {
        return docked + dockless + scooters;
    }
};

struct YearStats {

    int docked = 0;
    int dockless = 0;
    int scooters = 0;

    int total() const {
        return docked + dockless + scooters;
    }
};
