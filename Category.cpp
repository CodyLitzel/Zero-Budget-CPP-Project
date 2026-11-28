#include "Category.h"
#include <iostream>
#include <iomanip>

using namespace std;

Category::Category(const string& categoryName) : name(categoryName) {}

void Category::addTransaction(const Transaction& transaction) {
    transactions.push_back(transaction);
}

double Category::getTotal() const {
    double total = 0.0;
    for (const auto& transaction : transactions) {
        total += transaction.getAmount();
    }
    return total;
}

string Category::getName() const {
    return name;
}

void Category::displayItems() const {
    cout << endl << "--- " << name << " ---" << endl;
    if (transactions.empty()) {
        cout << "  (No items added yet)" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    for (const auto& tx : transactions) {
        cout << "  - " << tx.getDescription() << ": $" << tx.getAmount() << "\n";
    }
    cout << "  Category Subtotal: $" << getTotal() << endl;
}