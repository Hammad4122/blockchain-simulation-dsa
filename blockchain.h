#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <vector>
#include <unordered_map>
#include <stack>
#include "block.h"
#include "transaction.h"

using namespace std;

class Blockchain {
private:
    vector<Block> chain;  // Linked List simulation using vector
    unordered_map<string, double> balances;  // Hash Map for balances
    vector<Transaction> transactionPool;
    stack<Block> undoStack;  // Stack for undo functionality
    int difficulty;
    double miningReward;
    
    Block createGenesisBlock();
    void updateBalances(const vector<Transaction>& transactions);
    
public:
    Blockchain();
    
    void addTransaction(const Transaction& transaction);
    void mineBlock();
    bool isChainValid() const;
    double getBalance(const string& address) const;
    Block getLatestBlock() const;
    
    void displayChain() const;
    void displayTransactionPool() const;
    void displayStatistics() const;
    
    bool undoLastBlock();
    
    // Getters
    int getChainLength() const { return chain.size(); }
    int getDifficulty() const { return difficulty; }
    double getMiningReward() const { return miningReward; }
    
    // Setters
    void setDifficulty(int newDifficulty);
    void setMiningReward(double newReward);
    
    // Additional getters for GUI
    const vector<Transaction>& getTransactionPool() const { return transactionPool; }
    const Block& getBlock(int index) const { return chain[index]; }
    const vector<Block>& getChain() const { return chain; }
};

#endif
