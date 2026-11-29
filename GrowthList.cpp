#include "GrowthList.h"

#include <iostream>

using namespace std;

// Adds a year in sorted order.
void GrowthList::addYear(int year,const YearStats& stats) {

    Year* newYear = new Year(year, stats);

    // Empty list.
    if (head == nullptr) {
        head = tail = newYear;
        return;
    }

    // Find insertion position.
    Year* current = head;

    while (current != nullptr &&
        current->year < year) {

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

// Displays the linked list.
void GrowthList::display() const {

    cout << "\n========== LINKED LIST DEPLOYMENT ==========\n";

    Year* current = head;

    while (current != nullptr) {

        const YearStats& s = current->stats;

        cout << "Year: " << current->year
            << " | Docked: " << s.docked
            << " | Dockless: " << s.dockless
            << " | Scooters: " << s.scooters
            << " | Total: " << s.total()
            << endl;

        current = current->nextYear;
    }
}

// Frees dynamically allocated nodes.
GrowthList::~GrowthList() {

    Year* current = head;

    while (current != nullptr) {

        Year* next = current->nextYear;

        delete current;

        current = next;
    }
}