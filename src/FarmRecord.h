#ifndef FARMRECORD_H
#define FARMRECORD_H

#include <string>
using namespace std;

class FarmRecord {
private:
    int year;
    string season;
    int day;
    int cropsSold;
    double cropRevenue;
    double livestockRevenue;
    double expenses;
    double totalRevenue;
    double netProfit;

public:
    FarmRecord();
	FarmRecord(int y, string s, int d, int cSold, double cRev, //This constructor takes in all the values from one row of the CSV file and stores them inside a FarmRecord object
		double lRev, double exp, double tRev, double nProfit); // Constructor to initialize all member variables

    int getYear() const;
    string getSeason() const;
    int getDay() const;
    int getCropsSold() const;
    double getCropRevenue() const;
    double getLivestockRevenue() const;
    double getExpenses() const;
    double getTotalRevenue() const;
    double getNetProfit() const;
};

#endif