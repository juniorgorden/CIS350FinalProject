#include <iostream>
#include <string>
#include <fstream>
using namespace std;

struct SystemRecord{
    string city;
    string state;
    string cityState;
    int year;
    int dockCount;
    int docklessCount;
    int scooterCount;
    string dockName;
    string docklessName;
    string scooterName;
};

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

    void setNextYear(Year* ny) {
        nextYear = ny;
    }

    void setLastYear(Year* ly) {
        lastYear = ly;
    }

};

class GrowthList {
private:
    Year* head = nullptr;
    Year* tail = nullptr;

public:
   void addYear(Year* newYear) {
       if (head == nullptr) {
           head = tail = newYear;
           return;
       }

       while (newYear->getYear() > head->getYear()) {
           Year* temp = newYear;
       }

       if (newYear->getYear() < head->getYear()) {
           newYear->setNextYear(head);
           head->setLastYear(newYear);
           head = newYear;
       }

       Year* temp = head;
       while (temp->getNextYear() != nullptr && temp->getYear() < newYear->getYear()) {
           temp = temp->getNextYear();
       }

       Year* yearAfter = temp->getNextYear();
       temp->setNextYear(newYear);
       newYear->setLastYear(temp);
       newYear->setNextYear(yearAfter);
   }


int main() {
        ifstream file("bikeshare.csv");
    if (!file) { // checks to see if file is available to get data
        cout << "Could not open this file" << endl;
        return 1;
    }
    string line;
    getline(file, line);
    cout << line << endl;

    return 0;
}

