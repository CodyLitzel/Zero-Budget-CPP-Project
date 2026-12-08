#include "httplib.h"
#include "json.hpp"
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
    string item;

    cout << endl << "Where's the money going?: ";
    getline(cin >> ws, item);

    cout << endl << "How much?: $";
    while (!(cin >> amount) || amount < 0) {
        cout << "INVALID. Positive value only: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Transaction newTransaction(item, amount);
    category.addTransaction(newTransaction);
    cout << endl << "Added '" << item << "' to " << category.getName() << "." << endl;
}

int main() {
    double income = 0.0;
    
    Category essentials("Essentials");
    Category wants("Wants");
    Category save("Savings");

    cout << "| ZERO-BASED BUDGET TOOL |" << endl;
    cout << endl << "Enter today's income: $";
    while (!(cin >> income) || income < 0) {
        cout << endl << "INVALID. Enter a valid income: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int choice = 0;
    while (choice != 5) {
        double totalAllocated = essentials.getTotal() + wants.getTotal() + save.getTotal();
        double leftover = income - totalAllocated;

        if (abs(leftover) < 0.005) {
            leftover = 0.0;
        }

        cout << endl << "| ASSIGN INCOME |" << endl;
        cout << fixed << setprecision(2);
        cout << endl << "Income:    $" << income << endl;
        cout << "Allocated: $" << totalAllocated << endl;
        cout << "Leftover:  $" << leftover;

        if (leftover == 0.0) {
            cout << " PERFECT!" << endl;
        } else if (leftover < 0.0) {
            cout << " OVER BUDGET!" << endl;
        } else {
            cout << " Remaining" << endl;
        }
        cout << endl << "| OPTIONS |" << endl;

        cout << endl << "1. Essentials" << endl;
        cout << "2. Wants" << endl;
        cout << "3. Savings" << endl;
        cout << "4. Budget Breakdown" << endl;
        cout << "5. Exit" << endl;
        cout << endl << "Enter a number (1-5): ";

        if (!(cin >> choice)) {
            cout << endl << "INVALID. Please enter a number between 1 and 5." << endl;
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
                getNeeds(save);
                break;
            case 4:
                essentials.displayItems();
                wants.displayItems();
                save.displayItems();
                break;
            case 5:
                if (leftover != 0.0) {
                    cout << endl << "A Zero-Based Budget should end with $0.00!" << endl;
                    cout << "All funds should receive a purpose." << endl;
                }
                cout << endl << "HAPPY BUDGETING!" << endl;
                break;
            default:
                cout << endl << "INVALID. Try again." << endl;
        }
    }

    return 0;
}