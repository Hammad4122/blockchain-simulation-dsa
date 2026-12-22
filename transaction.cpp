#include "transaction.h"
#include "logger.h"
#include <sstream>
#include <iostream>
#include <iomanip>

// External hash function declaration
string simpleHash(const string& input);

Transaction::Transaction(const string& from, const string& to, double amt) 
    : fromAddress(from), toAddress(to), amount(amt) {
    timestamp = time(nullptr);
    calculateHash();
}

void Transaction::calculateHash() {
    stringstream ss;
    ss << fromAddress << toAddress << fixed << setprecision(2) << amount << timestamp;
    transactionHash = simpleHash(ss.str());
}

void Transaction::display() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << fromAddress << " → " << toAddress << " : " << amount;
    ss << " [Hash: " << transactionHash.substr(0, 8) << "...]";
    
    // Use regular cout for display methods to maintain formatting
    std::cout << "  " << ss.str() << std::endl;
}

bool Transaction::isValid() const {
    // Basic validation
    if (fromAddress.empty() || toAddress.empty()) {
        return false;
    }
    
    if (amount <= 0) {
        return false;
    }
    
    if (fromAddress == toAddress) {
        return false;
    }
    
    return true;
}
