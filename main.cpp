#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cmath>
#include "Category.h"
#include "Transaction.h"

using namespace std;

void getNeeds(Category& category) {
    double amount;
    string description;

    cout << "Enter item: ";
    getline(cin >> ws, description);

    cout << "Enter amount: $";
    while (!(cin >> amount) || amount < 0) {
        cout << "INVALID. Please enter a positive number: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Transaction newTx(description, amount);
    category.addTransaction(newTx);
    cout << "Added '" << description << "' to " << category.getName() << ".\n";
}

int main() {
    double income = 0.0;
    
    Category essentials("Essentials");
    Category wants("Wants");
    Category goals("Savings");

    cout << "| ZERO-BASED BUDGET TOOL |\n";
    cout << "\nEnter today's income: $";
    while (!(cin >> income) || income < 0) {
        cout << "INVALID. Enter a valid income: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int choice = 0;
    while (choice != 5) {
        double totalAllocated = essentials.getTotal() + wants.getTotal() + goals.getTotal();
        double leftover = income - totalAllocated;

        if (abs(leftover) < 0.005) {
            leftover = 0.0;
        }

        cout << "\n| ASSIGN INCOME |\n";
        cout << fixed << setprecision(2);
        cout << "\nIncome:    $" << income << "\n";
        cout << "Allocated: $" << totalAllocated << "\n";
        cout << "Leftover:  $" << leftover;

        if (leftover == 0.0) {
            cout << "PERFECT!";
        } else if (leftover < 0.0) {
            cout << "OVER BUDGET!";
        } else {
            cout << " Remaining\n";
        }
        cout << "\n| OPTIONS |\n";

        cout << "\n1. Add Essential\n";
        cout << "2. Add Want\n";
        cout << "3. Add Savings\n";
        cout << "4. View Full Budget Breakdown\n";
        cout << "5. Exit\n";
        cout << "Enter a number (1-5): ";

        if (!(cin >> choice)) {
            cout << "INVALID. Please enter a number between 1 and 5.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1:
                getNeeds(essentials);
                break;
            case 2:
                getNeeds(wants);
                break;
            case 3:
                getNeeds(goals);
                break;
            case 4:
                essentials.displayItems();
                wants.displayItems();
                goals.displayItems();
                break;
            case 5:
                if (leftover != 0.0) {
                    cout << "\nA Zero-Based Budget should end with $0.00!\n";
                    cout << "\nAll funds should recieve a purpose.\n";
                }
                cout << "\nHAPPY BUDGETTING!\n";
                break;
            default:
                cout << "INVALID. Try again.\n";
        }
    }

    return 0;
}