#ifndef BLOCK_H
#define BLOCK_H

#include <string>
#include <vector>
#include <ctime>
#include "transaction.h"
#include "merkle_tree.h"

using namespace std;

class Block {
private:
    int index;
    string previousHash;
    string hash;
    time_t timestamp;
    vector<Transaction> transactions;
    int nonce;
    MerkleTree merkleTree;
    
    string calculateHash() const;
    
public:
    Block(int idx, const string& prevHash, const vector<Transaction>& txs);
    
    void mineBlock(int difficulty);
    string getHash() const { return hash; }
    string getPreviousHash() const { return previousHash; }
    int getIndex() const { return index; }
    time_t getTimestamp() const { return timestamp; }
    vector<Transaction> getTransactions() const { return transactions; }
    int getNonce() const { return nonce; }
    string getMerkleRoot() const;
    
    void display() const;
    bool isValid() const;
};

#endif
