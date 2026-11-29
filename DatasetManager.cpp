#include "DatasetManager.h"

#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

vector<string> DatasetManager::parseCSVLine(const string& line) {

    vector<string> fields;
    string field;
    bool insideQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {

        char c = line[i];

        if (c == '"') {

            if (insideQuotes &&
                i + 1 < line.size() &&
                line[i + 1] == '"') {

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

int DatasetManager::makeInt(const string& text) { //texts that look like 2,021 become 2021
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

bool DatasetManager::loadRecords(const string& filename) {

    ifstream file(filename);

    if (!file) {
        cout << "Could not open " << filename << endl;
        return false;
    }
    records.clear();

    string line;

    // Skip CSV header.
    getline(file, line);

    while (getline(file, line)) {

        vector<string> f = parseCSVLine(line);

        // Prevent invalid column access.
        if (f.size() <= 18) {
            continue;
        }

        SystemRecord r;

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

        records.push_back(r);
    }

    return true;

}

// Inserts a record if it does not already exist.
void DatasetManager::insertRecord(const SystemRecord& input) {

    for (const SystemRecord& current : records) {

        if (current.cityState == input.cityState &&
            current.year == input.year &&
            current.dockCount == input.dockCount &&
            current.docklessCount == input.docklessCount &&
            current.scooterCount == input.scooterCount &&
            current.scooterName == input.scooterName) {

            cout << "Record already exists." << endl;
            return;
        }
    }

    records.push_back(input);

    cout << "Record successfully inserted." << endl;
}

// Searches for a city and year.
const SystemRecord* DatasetManager::searchRecord(const string& cityState,int year) const {

    for (const SystemRecord& r : records) {

        if (r.cityState == cityState && r.year == year) {
            return &r;
        }
    }

    return nullptr;
}

// Updates the scooter count for a city and year.
bool DatasetManager::updateRecord(const string& cityState,int year,int newScooterCount) {

    for (SystemRecord& r : records) {

        if (r.cityState == cityState &&
            r.year == year) {

            r.scooterCount = newScooterCount;
            return true;
        }
    }
    return false;
}

// Displays all records.
void DatasetManager::displayRecords() const {

    for (size_t i = 0; i < records.size(); i++) {

        const SystemRecord& r = records[i];

        cout << i + 1 << ". "
            << r.cityState << " | "
            << r.year << " | "
            << r.dockCount << " | "
            << r.dockName << " | "
            << r.docklessCount << " | "
            << r.docklessName << " | "
            << r.scooterCount << " | "
            << r.scooterName << endl;
    }
}

// Returns the original records.
const vector<SystemRecord>&DatasetManager::getRecords() const {
    return records;
}

// Returns the number of loaded records.
size_t DatasetManager::getRecordCount() const {
    return records.size();
}

// // Returns range of years (still in progress) Rami edited this, I believe I was already working on the same thing, check it out, if it turns out to be different
// vector<const SystemRecord *> DatasetManager::rangeQuery(int from, int to) const {  // feel free to discard my commenting and continue working
//     vector<const SystemRecord *> result;

//     if (from > to) {
//         return result;
//     }

//     for (const SystemRecord& record : records) {
//         if (record.year >= from && record.year <= to) {
//             result.push_back(&record);
//         }
//     }
//     return result;
// }
