#include <iostream>
#include "FarmDataManager.h"
#include "FarmAdvisor.h"
#include <limits>
using namespace std;

void displayMenu() {
    cout << "\n===== Farm Data Analyzer =====\n";
    cout << "1. Load CSV file\n";
    cout << "2. Display all records\n";
    cout << "3. Report: Profit by season\n";
    cout << "4. Report: Revenue comparison\n";
    cout << "5. Report: Profit by year\n";
    cout << "6. Show recommendation\n";
    cout << "7. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    FarmDataManager manager;
    FarmAdvisor advisor;

    int choice;
    string fileName;

    do {
        displayMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Try again.\n";
            continue;
        }

        switch (choice) {
        case 1:
            cout << "Enter CSV file name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, fileName);

            if (manager.loadFromCSV(fileName)) {
                cout << "File loaded successfully.\n";
                cout << "Records loaded: " << manager.getRecordCount() << endl;
            }
            else {
                cout << "Failed to load file.\n";
            }
            break;

        case 2:
            manager.displayAllRecords();
            break;

        case 3:
            manager.reportProfitBySeason();
            break;

        case 4:
            manager.reportRevenueComparison();
            break;

        case 5:
            manager.reportProfitByYear();
            break;

        case 6:
            cout << "\n" << advisor.generateRecommendation(manager) << endl;
            break;

        case 7:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

    return 0;
}