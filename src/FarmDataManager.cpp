#include "FarmDataManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <iomanip>

bool FarmDataManager::loadFromCSV(const string& fileName) { // Load data from CSV file
    ifstream fin(fileName);

    if (!fin.is_open()) {
        cout << "Error: Could not open file.\n";
        return false;
    }

    records.clear();

    string line;
    getline(fin, line); // skip header

    while (getline(fin, line)) { //This code reads each line from the CSV file, splits it into values, converts those values into the correct data types, and stores them as objects in a list.
        if (line.empty()) {
            continue;
        }

        stringstream ss(line); //ss is a stringstream object that lets us read data from a line of text
        string part;

        int year, day, cropsSold;
        string season;
        double cropRevenue, livestockRevenue, expenses, totalRevenue, netProfit;

        getline(ss, part, ',');
		year = stoi(part); //stoi converts a string into an integer

        getline(ss, season, ',');

        getline(ss, part, ',');
        day = stoi(part);

        getline(ss, part, ',');
        cropsSold = stoi(part);

        getline(ss, part, ',');
        cropRevenue = stod(part);

        getline(ss, part, ',');
        livestockRevenue = stod(part);

        getline(ss, part, ',');
        expenses = stod(part);

        getline(ss, part, ',');
        totalRevenue = stod(part);

        getline(ss, part, ',');
        netProfit = stod(part);

        FarmRecord record(year, season, day, cropsSold, cropRevenue,
            livestockRevenue, expenses, totalRevenue, netProfit);

        records.push_back(record);
    }

    fin.close();
    return true;
}

void FarmDataManager::displayAllRecords() const {
    if (records.empty()) {
        cout << "No records loaded.\n";
        return;
    }

	for (int i = 0; i < records.size(); i++) { // Display each record in a readable format
        cout << "Year: " << records[i].getYear()
            << " | Season: " << records[i].getSeason()
            << " | Day: " << records[i].getDay()
            << " | Crop Revenue: $" << records[i].getCropRevenue()
            << " | Livestock Revenue: $" << records[i].getLivestockRevenue()
            << " | Expenses: $" << records[i].getExpenses()
            << " | Net Profit: $" << records[i].getNetProfit() << endl;
    }
}

void FarmDataManager::reportProfitBySeason() const {
    if (records.empty()) {
        cout << "No records loaded.\n";
        return;
    }

	map<string, double> seasonProfit; // This map will store the total profit for each season. The key is the season name (e.g., "Spring") and the value is the total profit for that season.

	for (int i = 0; i < records.size(); i++) { // Aggregate profit by season
		seasonProfit[records[i].getSeason()] += records[i].getNetProfit(); // Aggregate profit by season
    }

    cout << "\n=== Profit by Season ===\n";
	for (map<string, double>::const_iterator it = seasonProfit.begin(); it != seasonProfit.end(); ++it) { // Print profit by season
		cout << it->first << ": $" << fixed << setprecision(2) << it->second << endl;   // Print profit by season
    }
}

void FarmDataManager::reportRevenueComparison() const {
    if (records.empty()) {
        cout << "No records loaded.\n";
        return;
    }

    double cropTotal = 0;
    double livestockTotal = 0;

	for (int i = 0; i < records.size(); i++) { // Aggregate total revenue for crops and livestock
		cropTotal += records[i].getCropRevenue(); // This loop goes through all the records and adds up the crop revenue and livestock revenue separately. At the end, we will have the total revenue for crops and livestock across all records.
        livestockTotal += records[i].getLivestockRevenue();
    }

    cout << "\n=== Revenue Comparison ===\n";
    cout << "Total Crop Revenue: $" << fixed << setprecision(2) << cropTotal << endl;
    cout << "Total Livestock Revenue: $" << fixed << setprecision(2) << livestockTotal << endl;
}

void FarmDataManager::reportProfitByYear() const {
    if (records.empty()) {
        cout << "No records loaded.\n";
        return;
    }

    map<int, double> yearProfit;

	for (int i = 0; i < records.size(); i++) { // Aggregate profit by year
		yearProfit[records[i].getYear()] += records[i].getNetProfit(); // Aggregate profit by year
    }

    cout << "\n=== Profit by Year ===\n";
	for (map<int, double>::const_iterator it = yearProfit.begin(); it != yearProfit.end(); ++it) { // Print profit by year
		cout << "Year " << it->first << ": $" << fixed << setprecision(2) << it->second << endl; // Print profit by year
    }
}

string FarmDataManager::getMostProfitableSeason() const { // Determine the most profitable season
	if (records.empty()) { // Check if there are any records loaded
        return "No data";
    }

    map<string, double> seasonProfit;

	for (int i = 0; i < records.size(); i++) { // Aggregate profit by season
		seasonProfit[records[i].getSeason()] += records[i].getNetProfit(); // Aggregate profit by season
    }

    string bestSeason = "";
	double maxProfit = -1e9; // Initialize maxProfit to a very small number to ensure any season's profit will be higher.

	for (map<string, double>::const_iterator it = seasonProfit.begin(); it != seasonProfit.end(); ++it) { //This loop goes through all the seasons stored in the map and compares their total profits.
        if (it->second > maxProfit) {            // If it finds a season with a higher profit, it updates the current maximum and stores that season. At the end, it gives the most profitable season.
            maxProfit = it->second;
            bestSeason = it->first;             //This finds the season that made the most money.
        }
    }

    return bestSeason;
}
 
string FarmDataManager::getBestRevenueSource() const { // Determine whether crops or livestock is the stronger revenue source
    double cropTotal = 0;
    double livestockTotal = 0;

	for (int i = 0; i < records.size(); i++) {  // loops through every farmREcord in the vector and adds up the total crop
        cropTotal += records[i].getCropRevenue(); //revenue and total livestock revenue separately. At the end, it compares the two totals to determine which one is higher.
        livestockTotal += records[i].getLivestockRevenue();
    }

    if (cropTotal > livestockTotal) {
        return "crops";
    }
    else {
        return "livestock";
    }
}

double FarmDataManager::getTotalProfit() const { // Calculate total profit across all records
    double total = 0;

    for (int i = 0; i < records.size(); i++) {
        total += records[i].getNetProfit();
    }

    return total;
}

int FarmDataManager::getRecordCount() const { // Return the number of records loaded
    return records.size();
}