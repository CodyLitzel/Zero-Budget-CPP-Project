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

    cout << "Enter priority expense: ";
    getline(cin >> ws, description);

    cout << "Enter amount: $";
    while (!(cin >> amount) || amount < 0) {
        cout << "Invalid amount. Please enter a positive number: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    Transaction newTx(description, amount);
    category.addTransaction(newTx);
    cout << "Added '" << description << "' to " << category.getName() << ".\n";
}

int main() {
    double income = 0.0;
    
    Category essentials("Essentials (Bills & Needs)");
    Category wants("Wants");
    Category goals("Savings & Goals");

    cout << "=== ZERO-BASED BUDGET ===\n";
    cout << "Enter your current monthly income: $";
    while (!(cin >> income) || income < 0) {
        cout << "Invalid input. Enter a valid income: $";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int choice = 0;
    while (choice != 5) {
        double totalAllocated = essentials.getTotal() + wants.getTotal() + goals.getTotal();
        double leftover = income - totalAllocated;

        // Avoid floating-point -0.00 or tiny rounding errors
        if (abs(leftover) < 0.005) {
            leftover = 0.0;
        }

        cout << "\n========================================\n";
        cout << fixed << setprecision(2);
        cout << "Income:    $" << income << "\n";
        cout << "Allocated: $" << totalAllocated << "\n";
        cout << "Leftover:  $" << leftover;

        if (leftover == 0.0) {
            cout << " [ZERO-BASED TARGET MET!]";
        } else if (leftover < 0.0) {
            cout << " [WARNING: OVER BUDGET!]";
        } else {
            cout << " [Assign these remaining dollars]";
        }
        cout << "\n========================================\n";

        cout << "1. Add Essential (Bills/Needs)\n";
        cout << "2. Add Want\n";
        cout << "3. Add Goal/Savings\n";
        cout << "4. View Full Budget Breakdown\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number (1-5).\n";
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
                    cout << "\nReminder: A true Zero-Based Budget ends at $0.00 leftover!\n";
                }
                cout << "Exiting budget tool. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}