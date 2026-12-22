#include "block.h"
#include <sstream>
#include <iomanip>
#include <iostream>
#include <chrono>

// Simple SHA-256 simulation (for educational purposes)
string simpleHash(const string& input) {
    hash<string> hasher;
    size_t hashValue = hasher(input);
    
    stringstream ss;
    ss << hex << hashValue;
    return ss.str();
}

Block::Block(int idx, const string& prevHash, const vector<Transaction>& txs) 
    : index(idx), previousHash(prevHash), transactions(txs), nonce(0) {
    timestamp = time(nullptr);
    
    // Build Merkle tree from transactions
    vector<string> txHashes;
    for (const auto& tx : transactions) {
        txHashes.push_back(tx.getHash());
    }
    merkleTree = MerkleTree(txHashes);
    
    hash = calculateHash();
}

string Block::calculateHash() const {
    stringstream ss;
    ss << index << previousHash << timestamp << getMerkleRoot() << nonce;
    return simpleHash(ss.str());
}

void Block::mineBlock(int difficulty) {
    string target(difficulty, '0');
    
    cout << "Mining block " << index << "..." << endl;
    
    auto startTime = chrono::steady_clock::now();
    const auto maxMiningTime = chrono::seconds(10); // 10-second timeout for GUI
    
    while (hash.substr(0, difficulty) != target) {
        nonce++;
        hash = calculateHash();
        
        // Check timeout to prevent hanging
        auto currentTime = chrono::steady_clock::now();
        if (currentTime - startTime > maxMiningTime) {
            cout << "Mining timeout reached! Using current hash." << endl;
            break;
        }
        
        // Show progress every 50000 iterations (reduced for faster feedback)
        if (nonce % 50000 == 0) {
            cout << "Nonce: " << nonce << ", Hash: " << hash.substr(0, 10) << "..." << endl;
        }
    }
    
    cout << "Block mined: " << hash << endl;
    cout << "Nonce: " << nonce << endl;
}

string Block::getMerkleRoot() const {
    return merkleTree.getRoot();
}

void Block::display() const {
    cout << "\n--- Block " << index << " ---" << endl;
    cout << "Hash: " << hash << endl;
    cout << "Previous Hash: " << previousHash << endl;
    cout << "Timestamp: " << ctime(&timestamp);
    cout << "Merkle Root: " << getMerkleRoot() << endl;
    cout << "Nonce: " << nonce << endl;
    cout << "Transactions (" << transactions.size() << "):" << endl;
    
    for (size_t i = 0; i < transactions.size(); i++) {
        cout << "  " << (i + 1) << ". ";
        transactions[i].display();
    }
}

bool Block::isValid() const {
    // Verify hash
    if (hash != calculateHash()) {
        return false;
    }
    
    // Verify Merkle tree
    vector<string> txHashes;
    for (const auto& tx : transactions) {
        txHashes.push_back(tx.getHash());
    }
    MerkleTree tempTree(txHashes);
    
    return tempTree.getRoot() == getMerkleRoot();
}
