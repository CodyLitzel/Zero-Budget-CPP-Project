#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>
#include <vector>
#include "Transaction.h"

// Represents a budget category containing multiple transactions.
class Category {
private:
    std::string name;
    std::vector<Transaction> transactions;

public:
    void clearTransactions();
    const std::vector<Transaction>& getTransactions() const;
    
    explicit Category(const std::string& categoryName);
    void addTransaction(const Transaction& transaction);
    double getTotal() const;
    std::string getName() const;
    
    // Displays all transactions in the category with their amounts and the total allocated amount.
    void displayItems() const;
};

#endif 