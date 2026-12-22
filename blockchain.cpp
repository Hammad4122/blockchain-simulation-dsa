#include "blockchain.h"
#include "logger.h"
#include <iostream>
#include <algorithm>

Blockchain::Blockchain() : difficulty(1), miningReward(10.0) {
    chain.push_back(createGenesisBlock());
    balances["SYSTEM"] = 1000000.0;  // Initial system balance for mining rewards
    
    // Add some initial balances for testing
    balances["Zain"] = 1000.0;
    balances["Ali"] = 1000.0;
    balances["Usman"] = 1000.0;
}

Block Blockchain::createGenesisBlock() {
    vector<Transaction> genesisTransactions;
    // Genesis block with empty transactions
    Transaction genesis("GENESIS", "SYSTEM", 0);
    genesisTransactions.push_back(genesis);
    
    Block genesisBlock(0, "0", genesisTransactions);
    Logger::success("Genesis block created successfully!", "BLOCKCHAIN");
    return genesisBlock;
}

void Blockchain::addTransaction(const Transaction& transaction) {
    if (!transaction.isValid()) {
        Logger::error("Invalid transaction rejected", "BLOCKCHAIN");
        return;
    }
    
    // Check if sender has sufficient balance (except for genesis transactions)
    if (transaction.getFromAddress() != "GENESIS" && transaction.getFromAddress() != "SYSTEM") {
        double senderBalance = getBalance(transaction.getFromAddress());
        if (senderBalance < transaction.getAmount()) {
            std::stringstream ss;
            ss << std::fixed << std::setprecision(2);
            ss << "Insufficient balance for " << transaction.getFromAddress() 
               << "! Current: " << senderBalance << ", Required: " << transaction.getAmount();
            Logger::error(ss.str(), "BLOCKCHAIN");
            return;
        }
    }
    
    transactionPool.push_back(transaction);
    Logger::logTransaction(transaction.getFromAddress(), transaction.getToAddress(), 
                          transaction.getAmount(), transaction.getHash());
}

void Blockchain::mineBlock() {
    if (transactionPool.empty()) {
        Logger::warning("No transactions available to mine", "MINING");
        return;
    }
    
    Logger::info("Starting mining process...", "MINING");
    
    // Add mining reward transaction
    Transaction miningReward("SYSTEM", "MINER", this->miningReward);
    transactionPool.push_back(miningReward);
    
    // Save current state for undo
    if (chain.size() > 1) {  // Don't save genesis block
        undoStack.push(chain.back());
    }
    
    Block newBlock(chain.size(), getLatestBlock().getHash(), transactionPool);
    Logger::info("Mining block #" + std::to_string(newBlock.getIndex()) + " with " + 
                std::to_string(transactionPool.size()) + " transactions...", "MINING");
    
    newBlock.mineBlock(difficulty);
    
    chain.push_back(newBlock);
    updateBalances(transactionPool);
    
    Logger::logBlockMined(newBlock.getIndex(), newBlock.getHash(), transactionPool.size());
    transactionPool.clear();
}

void Blockchain::updateBalances(const vector<Transaction>& transactions) {
    for (const auto& tx : transactions) {
        // Deduct from sender (except GENESIS and SYSTEM)
        if (tx.getFromAddress() != "GENESIS") {
            balances[tx.getFromAddress()] -= tx.getAmount();
        }
        
        // Add to receiver
        balances[tx.getToAddress()] += tx.getAmount();
    }
}

bool Blockchain::isChainValid() const {
    for (size_t i = 1; i < chain.size(); i++) {
        const Block& currentBlock = chain[i];
        const Block& previousBlock = chain[i - 1];
        
        // Check if current block is valid
        if (!currentBlock.isValid()) {
            return false;
        }
        
        // Check if current block points to previous block
        if (currentBlock.getPreviousHash() != previousBlock.getHash()) {
            return false;
        }
    }
    
    return true;
}

double Blockchain::getBalance(const string& address) const {
    auto it = balances.find(address);
    return (it != balances.end()) ? it->second : 0.0;
}

Block Blockchain::getLatestBlock() const {
    return chain.back();
}

void Blockchain::displayChain() const {
    Logger::printHeader("Blockchain Display");
    
    std::stringstream ss;
    ss << "Chain Length: " << chain.size() << " blocks | Difficulty: " << difficulty;
    Logger::info(ss.str(), "BLOCKCHAIN");
    
    for (const auto& block : chain) {
        block.display();
        Logger::printSeparator('-', 50);
    }
}

void Blockchain::displayTransactionPool() const {
    Logger::printHeader("Transaction Pool");
    
    if (transactionPool.empty()) {
        Logger::info("No pending transactions", "POOL");
        return;
    }
    
    std::stringstream ss;
    ss << "Pending Transactions: " << transactionPool.size();
    Logger::info(ss.str(), "POOL");
    
    for (size_t i = 0; i < transactionPool.size(); i++) {
        std::stringstream txInfo;
        txInfo << "Transaction " << (i + 1) << ":";
        Logger::info(txInfo.str(), "POOL");
        transactionPool[i].display();
    }
}

void Blockchain::displayStatistics() const {
    Logger::printHeader("Blockchain Statistics");
    
    // Basic stats
    Logger::info("Total Blocks: " + std::to_string(chain.size()), "STATS");
    Logger::info("Mining Difficulty: " + std::to_string(difficulty), "STATS");
    
    std::stringstream rewardSS;
    rewardSS << std::fixed << std::setprecision(2) << "Mining Reward: " << miningReward;
    Logger::info(rewardSS.str(), "STATS");
    
    Logger::info("Pending Transactions: " + std::to_string(transactionPool.size()), "STATS");
    Logger::info("Undo Stack Size: " + std::to_string(undoStack.size()), "STATS");
    
    // Calculate total transactions
    int totalTransactions = 0;
    for (const auto& block : chain) {
        totalTransactions += block.getTransactions().size();
    }
    Logger::info("Total Transactions: " + std::to_string(totalTransactions), "STATS");
    
    Logger::printSubHeader("Account Balances");
    for (const auto& balance : balances) {
        if (balance.second != 0) {
            Logger::logBalance(balance.first, balance.second);
        }
    }
    
    std::string validityStatus = isChainValid() ? "VALID" : "INVALID";
    if (isChainValid()) {
        Logger::success("Blockchain is " + validityStatus, "VALIDATION");
    } else {
        Logger::error("Blockchain is " + validityStatus, "VALIDATION");
    }
}

bool Blockchain::undoLastBlock() {
    if (chain.size() <= 1) {  // Cannot undo genesis block
        Logger::warning("Cannot undo genesis block", "BLOCKCHAIN");
        return false;
    }
    
    // Get the last block to undo its transactions
    Block lastBlock = chain.back();
    vector<Transaction> transactions = lastBlock.getTransactions();
    
    Logger::info("Undoing block #" + std::to_string(lastBlock.getIndex()) + " with " + 
                std::to_string(transactions.size()) + " transactions", "BLOCKCHAIN");
    
    // Reverse the balance changes
    for (const auto& tx : transactions) {
        // Add back to sender (except GENESIS)
        if (tx.getFromAddress() != "GENESIS") {
            balances[tx.getFromAddress()] += tx.getAmount();
        }
        
        // Deduct from receiver
        balances[tx.getToAddress()] -= tx.getAmount();
        
        // Add transaction back to pool (except mining reward)
        if (tx.getFromAddress() != "SYSTEM") {
            transactionPool.push_back(tx);
        }
    }
    
    // Remove the last block
    chain.pop_back();
    
    Logger::success("Block successfully reverted", "BLOCKCHAIN");
    return true;
}

void Blockchain::setDifficulty(int newDifficulty) {
    if (newDifficulty >= 1 && newDifficulty <= 6) {  // Reasonable range
        difficulty = newDifficulty;
        Logger::info("Mining difficulty set to: " + std::to_string(difficulty), "BLOCKCHAIN");
    } else {
        cout << "Invalid difficulty! Please use value between 1-6." << endl;
    }
}

void Blockchain::setMiningReward(double newReward) {
    if (newReward > 0) {
        miningReward = newReward;
        cout << "Mining reward set to: " << miningReward << endl;
    } else {
        cout << "Invalid reward! Must be positive." << endl;
    }
}
