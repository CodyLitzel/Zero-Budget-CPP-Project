#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction {
    private:
        std::string description;
        double amount;

    public:
        Transaction(const std::string& desc, double amt) : description(desc), amount(amt) {}
        std::string getDescription() const {
            return description;
        }
        double getAmount() const {
            return amount;
        }
};

#endif // TRANSACTION_H