#include <iostream>
#include "blockchain.h"
#include "gui.h"
#include "logger.h"

using namespace std;

int main() {
    // Initialize the logging system
    Logger::init("algochain_gui.log", LogLevel::INFO);
    Logger::enableFile(true);
    
    Logger::printHeader("AlgoChain - Blockchain Simulation GUI");
    Logger::logSystemEvent("Initializing AlgoChain GUI application...");
    
    // Create blockchain instance
    Blockchain blockchain;
    Logger::logSystemEvent("Blockchain instance created with genesis block");
    
    // Add some test transactions for demonstration
    Transaction tx1("Zain", "Ali", 50.0);
    Transaction tx2("Ali", "Usman", 25.0);
    blockchain.addTransaction(tx1);
    blockchain.addTransaction(tx2);
    Logger::logSystemEvent("Demo transactions added to transaction pool");
    
    // Create and run GUI
    BlockchainGUI gui(&blockchain);
    
    Logger::logSystemEvent("Starting GUI application...");
    gui.run();
    
    Logger::logSystemEvent("GUI application terminated");
    Logger::logSystemEvent("Thank you for using AlgoChain!");
    Logger::cleanup();
    return 0;
}
