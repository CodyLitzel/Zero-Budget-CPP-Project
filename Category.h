#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>
#include <vector>
#include "Transaction.h"

class Category {
private:
    std::string name;
    std::vector<Transaction> transactions;

public:
    explicit Category(const std::string& categoryName);

    void addTransaction(const Transaction& transaction);
    double getTotal() const;
    std::string getName() const;
    void displayItems() const;
};

#endif // CATEGORY_H