#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map> // helps match year to stats with a lookup table
#include <chrono> // to analyze time of data structures used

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

int makeInt(const string& text) { //texts that look like 2,021 become 2021
    string digits;  //stores digit characters

    for (char c : text) { // this for loop will look at all characters and check if they are digits then keep it
        if (c >= '0' && c <= '9') {
            digits += c;
        }
    }
    if (digits.empty()) { //if there is nothing left, the field is blank
        return 0;
    }
    return stoi(digits); // changes the digits text to and int
}

vector<SystemRecord> loadRecords(const string& filename) { // reads all of the csv file and returns all rows as a system record and will be stored as a list
    vector<SystemRecord> records;
    ifstream file(filename);
    if (!file) {
        cout << "Could not open " << filename << endl;
        return records;
    }
    string line; 
    getline(file, line); //skip header

    while (getline(file, line)) { //all data rows
        vector<string> f = parseCSVLine(line); //breaks the row into seperate fields

        SystemRecord r; // empty record to fill in
        r.city = f[3];
        r.state = f[4];
        r.cityState = f[5];
        r.year = makeInt(f[6]);
        r.dockCount = makeInt(f[9]);
        r.dockName = f[12];
        r.docklessCount = makeInt(f[13]);
        r.docklessName = f[15];
        r.scooterCount = makeInt(f[16]);
        r.scooterName = f[18];

        records.push_back(r); // add to list
    }
    return records;
}

//Added function to add records to the SystemRecord vector.
void insertRecord(vector<SystemRecord>& records, const SystemRecord& input) {

    for (const SystemRecord& currentRecord : records) {

        if (currentRecord.cityState == input.cityState && currentRecord.year == input.year
            && currentRecord.dockCount == input.dockCount && currentRecord.docklessCount == input.docklessCount
            && currentRecord.scooterCount == input.scooterCount && currentRecord.scooterName == input.scooterName) {
            cout << "Record exists" << endl;
            return;
            } // Checks if a record already exists and if so will print a notification
    }
    records.push_back(input); //inserts new information if it does not exsist
}

void printRecords(const vector<SystemRecord>& records, size_t index) {
    if (index >= records.size()) { // if all records are listed and there are no more to output, stop the outputting
        return;
    }
    const SystemRecord& r = records[index];
    cout << index + 1 << ". " << r.cityState << " | " << r.year << " | " << r.dockCount << " | " << r.dockName << " | " <<
        r.docklessCount << " | " << r.docklessName << " | " << r.scooterCount << " | " << r.scooterName << endl;

    printRecords(records, index + 1); // handles everything after this record
}

bool containsName(const vector<string>& names, const string& name) { //returns true if name is somewhere in the list of names, checking each name one at a time
    for (const string& n : names) {
        if (n == name) {
            return true; // true if name was found in the list
        }
    }
    return false; //false if name isnt in the list
}

//first method using a mapping function
map<int, YearStats> StatsUsingMap(const vector<SystemRecord>& records) {
    map<int, YearStats> stats; //year matched with totals for that year
    map<int, vector<string>> dockedNames; // year matched with the list of distinct docked names

    for(const SystemRecord& r :  records) { //looks at all records once
        if (r.dockName != "") { //blank name means no docked system
            if (!containsName(dockedNames[r.year], r.dockName)) { // if not in this years list yet add it
                dockedNames[r.year].push_back(r.dockName); 
            }
        }
        stats[r.year].dockless += r.docklessCount; // add this row's dockless systems
        stats[r.year].scooters += r.scooterCount; // add this row's scooter  systems
    }
    for (auto& entry : dockedNames) { //docked total equals how many names each year has
        stats[entry.first].docked = (int)entry.second.size();
    }
    return stats;
}

//second method using a scanning technique
YearStats statsForYearScan(const vector<SystemRecord>& records, int year) {
    YearStats result; //starts at 0 for entries
    vector<string> dockedNames;

    for (const SystemRecord& r : records) { //looks at every record one by one
        if (r.year == year) { // records from the year we are searching for
            if (r.dockName != "") { //name not blank
                if (!containsName(dockedNames, r.dockName)) {
                    dockedNames.push_back(r.dockName);
                }
            }
            result.dockless += r.docklessCount;
            result.scooters += r.scooterCount;
        }
    }
    result.docked = (int)dockedNames.size();
    return result;
}

void printStats(const string& label, int year, const YearStats& s) { //prints one line of statsd with its label
    cout << label << " " << year << " | Docked: " << s.docked << " | Dockless: " << 
        s.dockless << " | Scooters: " << s.scooters << " | Total: " << s.total() << endl;
}

void printAllYears(const vector<SystemRecord>& records, const map<int, YearStats>& stats) { //prints the stats for every year in the dataset to make sure the methods work for all years
    for (const auto& entry : stats) { // go through every year in the map
        int year = entry.first; //the year is the map's key

        printStats("Map: ", year, entry.second); //Method 1
        printStats("Scan:", year, statsForYearScan(records, year)); // Method 2
        cout << endl;
    }
}

int main() {


    vector<SystemRecord> records = loadRecords("bikeshare.csv"); // loads the file
    cout << "loaded " << records.size() << " records" << endl;

    auto startMapTimer = chrono::steady_clock::now(); //added timer for map

    map<int, YearStats> stats = StatsUsingMap(records); // prints using method 1

    auto endMapTimer = chrono::steady_clock::now();
    auto startScanTimer = chrono::steady_clock::now(); //added timer for scan

    printAllYears(records, stats);

    auto endScanTimer = chrono::steady_clock::now();

    //prints all data points, commented out for now so other print methods are easier to find in the output
    //printRecords(records, 0); // -----> all data is printed

    auto mapTimer = chrono::duration_cast<chrono::microseconds>(endMapTimer - startMapTimer); //calculates map time
    auto scanTimer = chrono::duration_cast<chrono::microseconds>(endScanTimer - startScanTimer); //calculates scan time
    cout << "Map time = " << mapTimer.count() << " microseconds" << endl; //prints map time
    cout << "Scan time = " << scanTimer.count() << " microseconds" << endl; //prints scan time

    return 0;
}
