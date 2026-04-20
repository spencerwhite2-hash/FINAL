#include "FarmRecord.h"

FarmRecord::FarmRecord() {
    year = 0;
    season = "";
    day = 0;
    cropsSold = 0;
    cropRevenue = 0;
    livestockRevenue = 0;
    expenses = 0;
    totalRevenue = 0;
    netProfit = 0;
}

FarmRecord::FarmRecord(int y, string s, int d, int cSold, double cRev, //This constructor takes in all the values from one row of the CSV file and stores them inside a FarmRecord object
    double lRev, double exp, double tRev, double nProfit) {
    year = y;
    season = s; //parementer names
    day = d;
    cropsSold = cSold;
    cropRevenue = cRev;
    livestockRevenue = lRev;
    expenses = exp;
    totalRevenue = tRev;
    netProfit = nProfit;
}

int FarmRecord::getYear() const { return year; } // Getter for year
string FarmRecord::getSeason() const { return season; } // Getter for season
int FarmRecord::getDay() const { return day; } // Getter for day
int FarmRecord::getCropsSold() const { return cropsSold; } // Getter for crops sold
double FarmRecord::getCropRevenue() const { return cropRevenue; } // Getter for crop revenue
double FarmRecord::getLivestockRevenue() const { return livestockRevenue; } // Getter for livestock revenue
double FarmRecord::getExpenses() const { return expenses; } // Getter for expenses
double FarmRecord::getTotalRevenue() const { return totalRevenue; } // Getter for total revenue
double FarmRecord::getNetProfit() const { return netProfit; } // Getter for net profit