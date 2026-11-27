#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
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

void printRecords(const vector<SystemRecord>& records, size_t index) {
    if (index >= records.size()) { // if all records are listed and there are no more to output, stop the outputting
        return;
    }
    const SystemRecord& r = records[index];
    cout << index + 1 << ". " << r.cityState << " | " << r.year << " | " << r.dockCount << " | " << r.dockName << " | " <<
        r.docklessCount << " | " << r.docklessName << " | " << r.scooterCount << " | " << r.scooterName << endl;

    printRecords(records, index + 1); // handles everything after this record
}


int main() {
    
    vector<SystemRecord> records = loadRecords("bikeshare.csv"); // loads the file
    cout << "loaded " << records.size() << " records" << endl;
    printRecords(records, 0); // start at the first index and print all records recursively untill all are printed
    return 0;
}
