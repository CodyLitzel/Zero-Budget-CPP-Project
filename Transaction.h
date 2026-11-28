#ifndef TRANSACTION_H
#define TRANSACTION_H

class Transaction {
public:
    Transaction();
    void process();
private:
    void validate();
    void execute();
};

#endif // TRANSACTION_H