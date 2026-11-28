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
        Category(const std::string& categoryName) : name(categoryName) {}

        void addTransaction(const Transaction& transaction) {
            transactions.push_back(transaction);
        }

        Category(string categoryName);

        double getTotal() const;
        std::string getName() const;
        void displayItems() const;
};

#endif // CATEGORY_H