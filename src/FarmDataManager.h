#ifndef FARMDATAMANAGER_H
#define FARMDATAMANAGER_H

#include <vector>
#include <string>
#include "FarmRecord.h"
using namespace std;

class FarmDataManager {
private:
	vector<FarmRecord> records; // Vector to store all farm records

public:
	bool loadFromCSV(const string& fileName); // Load data from CSV file
    void displayAllRecords() const;

    void reportProfitBySeason() const;
    void reportRevenueComparison() const;
    void reportProfitByYear() const;

    string getMostProfitableSeason() const;
    string getBestRevenueSource() const;
    double getTotalProfit() const;
    int getRecordCount() const;
};

#endif