#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <ctime>

using namespace std;

class Transaction {
private:
    string fromAddress;
    string toAddress;
    double amount;
    time_t timestamp;
    string transactionHash;
    
    void calculateHash();
    
public:
    Transaction(const string& from, const string& to, double amt);
    
    string getFromAddress() const { return fromAddress; }
    string getToAddress() const { return toAddress; }
    double getAmount() const { return amount; }
    time_t getTimestamp() const { return timestamp; }
    string getHash() const { return transactionHash; }
    
    void display() const;
    bool isValid() const;
};

#endif
