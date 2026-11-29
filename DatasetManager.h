#pragma once

#include "SystemRecord.h"
#include <vector>
#include <string>

using namespace std;

class DatasetManager {
private:

	vector<SystemRecord> records;

	vector<string> parseCSVLine(const string& line);

	int makeInt(const string& text);

public: 

	bool loadRecords(const string& filename);

	void insertRecord(const SystemRecord& input);

	const SystemRecord* searchRecord(const string& cityState,int year) const;

	bool updateRecord(
		const string& cityState,
		int year,
		int newScooterCount);

	void displayRecords() const;

	const vector<SystemRecord>& getRecords() const;

	size_t getRecordCount() const;

	//vector<const SystemRecord*> rangeQuery(int from, int to) const;

};
