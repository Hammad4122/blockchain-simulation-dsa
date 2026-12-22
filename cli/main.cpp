#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include "../blockchain.h"
#include "../transaction.h"
#include "../logger.h"

using namespace std;

void displayMenu() {
    Logger::printSeparator('=', 45);
    std::cout << "\033[1;36m";  // Bold cyan
    std::cout << "    AlgoChain: Blockchain Simulation" << std::endl;
    std::cout << "\033[0m";     // Reset
    Logger::printSeparator('=', 45);
    std::cout << "\033[1;33m";  // Bold yellow
    std::cout << " [1] Add Transaction" << std::endl;
    std::cout << " [2] Mine Block" << std::endl;
    std::cout << " [3] Display Blockchain" << std::endl;
    std::cout << " [4] Validate Blockchain" << std::endl;
    std::cout << " [5] Display Transaction Pool" << std::endl;
    std::cout << " [6] Display Balance" << std::endl;
    std::cout << " [7] Undo Last Block" << std::endl;
    std::cout << " [8] Display Statistics" << std::endl;
    std::cout << " [9] Exit" << std::endl;
    std::cout << "\033[0m";     // Reset
    Logger::printSeparator('-', 45);
    std::cout << "\033[1;32m Enter your choice: \033[0m";  // Bold green prompt
}

int main() {
    // Initialize the logging system
    Logger::init("algochain_cli.log", LogLevel::INFO);
    Logger::enableFile(true);
    
    Blockchain blockchain;
    
    Logger::printHeader("Welcome to AlgoChain - Blockchain Simulation!");
    Logger::logSystemEvent("Console application started");
    Logger::logSystemEvent("Blockchain initialized with genesis block");
    
    int choice;
    string from, to;
    double amount;
    
    while (true) {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1: {
                std::cout << "\033[1;36m Enter sender address: \033[0m";
                cin >> from;
                std::cout << "\033[1;36m Enter receiver address: \033[0m";
                cin >> to;
                std::cout << "\033[1;36m Enter amount: \033[0m";
                cin >> amount;
                
                Transaction tx(from, to, amount);
                blockchain.addTransaction(tx);
                Logger::success("Transaction added to pool!", "CLI");
                break;
            }
            
            case 2: {
                Logger::info("Starting mining process...", "CLI");
                auto start = chrono::high_resolution_clock::now();
                blockchain.mineBlock();
                auto end = chrono::high_resolution_clock::now();
                auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
                Logger::success("Block mined successfully in " + std::to_string(duration.count()) + " ms!", "CLI");
                break;
            }
            
            case 3:
                blockchain.displayChain();
                break;
                
            case 4:
                if (blockchain.isChainValid()) {
                    Logger::success("Blockchain is VALID!", "VALIDATION");
                } else {
                    Logger::error("Blockchain is INVALID!", "VALIDATION");
                }
                break;
                
            case 5:
                blockchain.displayTransactionPool();
                break;
                
            case 6: {
                std::cout << "\033[1;36m Enter address to check balance: \033[0m";
                string address;
                cin >> address;
                double balance = blockchain.getBalance(address);
                Logger::logBalance(address, balance);
                break;
            }
            
            case 7:
                if (blockchain.undoLastBlock()) {
                    Logger::success("Last block undone successfully!", "CLI");
                } else {
                    Logger::error("Cannot undo genesis block!", "CLI");
                }
                break;
                
            case 8:
                blockchain.displayStatistics();
                break;
                
            case 9:
                Logger::logSystemEvent("Thank you for using AlgoChain!");
                Logger::cleanup();
                return 0;
                
            default:
                Logger::warning("Invalid choice! Please try again.", "CLI");
        }
    }
    
    return 0;
}
