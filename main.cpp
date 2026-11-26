#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>



using namespace std;

struct SystemRecord{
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

class Year {
    private:
        int year;
        YearStats stats;

        Year* nextYear = nullptr;
        Year* lastYear = nullptr;
    
public:
    //Constructor
   
    Year(int y, YearStats s) : year(y), stats(s) {}

    int getYear() const {
        return year;
    }

    YearStats getStats() const {
        return stats;
    }

    Year* getNextYear() const {
        return nextYear;
    }

    Year* getLastYear() const {
        return lastYear;
    }

    void setNextYear(Year* next) {
        nextYear = next;
    }

    void setLastYear(Year* last) {
        lastYear = last;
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
        //was a while loop that didn't change condition could have 
        //become an infinite loop
        //Insert before head 
        if (newYear->getYear() < head->getYear()) {
            newYear->setNextYear(head);
            head->setLastYear(newYear);
            head = newYear;
            return;
        }


        //find insertion position
        Year* current = head;

        while (current != nullptr && current->getYear() < newYear->getYear()) {
            current = current->getNextYear();
        }

        // insert at end 
        if (current == nullptr) {
            tail->setNextYear(newYear);
            newYear->setLastYear(tail);
            tail = newYear;
            return;
        }

        //insert in middle 
        Year* previous = current->getLastYear();

        previous->setNextYear(newYear);
        newYear->setLastYear(previous);

        newYear->setNextYear(current);
        current->setLastYear(newYear);
    }

    void display() const {

        cout << "\n========== YEARLY DEPLOYMENT ==========\n";

        Year* current = head;

        while (current != nullptr) {
            YearStats s = current->getStats();

            cout << "Year: " << current->getYear()
                << " | Docked: " << s.docked
                << " | Dockless: " << s.dockless
                << " | Scooters: " << s.scooters
                << " | Total: " << s.total()
                << '\n';

            current = current->getNextYear();
        }
    }

    ~GrowthList() {
        Year* current = head;

        while (current != nullptr) {
            Year* next = current->getNextYear();
            delete current;
            current = next;
        }
    }
};
     
vector<string> parseCSVLine(const string& line) {
    vector<string> fields;
    string field;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];

        if (c == '"') {
            if (insideQuotes && i + 1 < line.size()
                && line[i + 1] == '"') {

                field += '"';
                i++;
            }
            else {
                insideQuotes = !insideQuotes;
            }
        }
        else if (c == ',' && !insideQuotes) {
            fields.push_back(field);
            field.clear();
        }
        else {
            field += c;
        }
    }

    fields.push_back(field);

    return fields;
}



int main() {
    ifstream file("bikeshare.csv");
    if (!file) { // checks to see if file is available to get data
         cout << "Could not open this file" << endl;
         return 1;
      }
     string line;
     getline(file, line);

     int shown = 0; //skip header
     while (getline(file, line) /*&& shown < 5*/) { //read data rows
         vector<string> f = parseCSVLine(line); // break the row into fields
         cout << f[3] << " | " //city
             << f[4] << " | "   //state
             << f[5] << " | "   //cityState
             << f[6] << " | "   //year
             << f[9] << " | "   //dockCount
             << f[12] << " | "  //dockName
             << f[13] << " | "  //docklessCount
             << f[15] << " | "  //docklessName
             << f[16] << " | "  //scooterCount
             << f[18] << endl;  //scooterName
        // shown++; //increment counter to stop at 5 (THIS  IS A TEST TRIAL) ------> we need to change it to n amount 
     }
     return 0;
}

