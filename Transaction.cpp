#include "Transaction.h"

using namespace std;

Transaction::Transaction(const string& description, double amount)
    : description(description), amount(amount) {}

string Transaction::getDescription() const {
    return description;
}

double Transaction::getAmount() const {
    return amount;
    
}