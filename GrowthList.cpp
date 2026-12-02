#include "GrowthList.h"

#include <iostream>

using namespace std;

// Adds a year in sorted order.
void GrowthList::addYear(int year, const YearStats& stats) {

    Year* newYear = new Year(year, stats);

    // Empty list.
    if (head == nullptr) {
        head = tail = newYear;
        return;
    }

    // insert at the end if the year is greater than the current tail
    if (year > tail->year) {
        tail->nextYear = newYear;
        newYear->lastYear = tail;
        tail = newYear;
        return;
    }

    // find insertion position
    Year* current = head;

    while (current != nullptr && current->year < year) {

        current = current->nextYear;
    }

    // Update if year already exists.
    if (current != nullptr && current->year == year) {

        current->stats = stats;
        delete newYear;
        return;
    }

    // Insert before head.
    if (current == head) {

        newYear->nextYear = head;
        head->lastYear = newYear;
        head = newYear;

        return;
    }

    // Insert at the end.
    if (current == nullptr) {

        tail->nextYear = newYear;
        newYear->lastYear = tail;
        tail = newYear;

        return;
    }

    // Insert in the middle.
    Year* previous = current->lastYear;

    previous->nextYear = newYear;
    newYear->lastYear = previous;

    newYear->nextYear = current;
    current->lastYear = newYear;
}

//Searches for a particular year 
const YearStats* GrowthList::searchYear(int year) const {

    Year* current = head;

    while (current != nullptr) {
        if (current->year == year) {
            return &current->stats;
        }
        if (current->year > year) {
            break;
        }
        current = current->nextYear;
    }
    return nullptr;
}


// Displays the linked list.
void GrowthList::display() const {

    cout << "\n========== LINKED LIST DEPLOYMENT ==========\n";

    if (head == nullptr) {
        cout << "List is empty. \n";
        return;
    }

    Year* current = head;

    while (current != nullptr) {

        const YearStats& s = current->stats;

        cout << "Year: " << current->year
            << " | Docked: " << current->stats.docked
            << " | Dockless: " << current->stats.dockless
            << " | Scooters: " << current->stats.scooters
            << " | Total: " << current->stats.total()
            << endl;

        current = current->nextYear;
    }
}

// Returns the number of years stored.
int GrowthList::getSize() const {

    int count = 0;

    Year* current = head;

    while (current != nullptr) {
        count++;
        current = current->nextYear;
    }

    return count;
}

// Displays statistics between two years.
void GrowthList::displayRange(int startYear, int endYear) const {

    cout << "\n========== LINKED LIST RANGE QUERY ==========\n";

    if (startYear > endYear) {
        cout << "Invalid year range.\n";
        return;
    }

    Year* current = head;

    bool found = false;

    while (current != nullptr) {

        if (current->year >= startYear &&
            current->year <= endYear) {

            cout << "Year: " << current->year
                << " | Docked: " << current->stats.docked
                << " | Dockless: " << current->stats.dockless
                << " | Scooters: " << current->stats.scooters
                << " | Total: " << current->stats.total()
                << endl;

            found = true;
        }

        current = current->nextYear;
    }

    if (!found) {
        cout << "No years found in this range.\n";
    }
}

//converts linked list to a vecotr for faster time complexity reasons
vector<pair<int, YearStats>> GrowthList::toVector() const {
    vector<pair<int, YearStats>> result; // empty vector to store the data fro mthe linked list
    Year* current = head; //pointer to first node in list
    while (current != nullptr) { //loops untill no more pointers in the list
        result.push_back({ current->year, current->stats }); //puts the current node's data into the vector
        current = current->nextYear; 
    }
    return result; //returns the vector that now has the linked list data
}

// deletes all nodes in the linked list
void GrowthList::clear() {
    Year* current = head;
    while (current != nullptr) {
        Year* next = current->nextYear;
        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
}

// Frees dynamically allocated nodes.
GrowthList::~GrowthList() {

    clear();
}

// Move constructor.
GrowthList::GrowthList(GrowthList&& other) noexcept {

    head = other.head;
    tail = other.tail;

    other.head = nullptr;
    other.tail = nullptr;
}

// Move assignment operator.
GrowthList& GrowthList::operator=(GrowthList&& other) noexcept {

    if (this != &other) {
        clear();

        head = other.head;
        tail = other.tail;

        other.head = nullptr;
        other.tail = nullptr;
    }
    return *this;
}
