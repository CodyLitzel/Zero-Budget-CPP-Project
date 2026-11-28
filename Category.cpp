#include "Category.h"
#include <iostream>
#include <iomanip>

using namespace std;

Category::Category(string categoryName) : name(categoryName) {}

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
    cout << "Category: " << name << endl;
    cout << "Transactions:" << endl;
    for (const auto& transaction : transactions) {
        cout << " - " << transaction.getDescription() << ": $" << fixed << setprecision(2) << transaction.getAmount() << endl;
    }
    cout << "Total: $" << fixed << setprecision(2) << getTotal() << endl;
}