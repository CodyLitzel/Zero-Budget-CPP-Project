#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>


class Transaction {
    private:
        std::string item;
        double amount;

    public:
        Transaction(const std::string& item, double amount);
        std::string getItem() const;
        double getAmount() const;
};

#endif