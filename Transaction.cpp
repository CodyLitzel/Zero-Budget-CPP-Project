#include "Transaction.h"

using namespace std;


Transaction::Transaction(const string& item, double amount)
    : item(item), amount(amount) {}

string Transaction::getItem() const {
    return item;
}

double Transaction::getAmount() const {
    return amount;
    
}