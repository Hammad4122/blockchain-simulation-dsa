#include "logger.h"

// Static member definitions
LogLevel Logger::currentLogLevel = LogLevel::INFO;
bool Logger::enableConsoleOutput = true;
bool Logger::enableFileOutput = false;
std::ofstream Logger::logFile;

void Logger::init(const std::string& filename, LogLevel level) {
    currentLogLevel = level;
    
    if (enableFileOutput) {
        logFile.open(filename, std::ios::app);
        if (logFile.is_open()) {
            log(LogLevel::INFO, "Logger initialized - File logging enabled: " + filename, "LOGGER");
        } else {
            log(LogLevel::WARNING, "Failed to open log file: " + filename, "LOGGER");
            enableFileOutput = false;
        }
    }
    
    if (enableConsoleOutput) {
        log(LogLevel::INFO, "AlgoChain Logger initialized", "LOGGER");
    }
}

void Logger::setLogLevel(LogLevel level) {
    currentLogLevel = level;
}

void Logger::enableConsole(bool enable) {
    enableConsoleOutput = enable;
}

void Logger::enableFile(bool enable) {
    enableFileOutput = enable;
}

std::string Logger::getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    ss << "." << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}

std::string Logger::getLevelString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO ";
        case LogLevel::WARNING: return "WARN ";
        case LogLevel::ERROR:   return "ERROR";
        case LogLevel::SUCCESS: return "SUCC ";
        default:                return "UNKNW";
    }
}

std::string Logger::getColorCode(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "\033[36m";  // Cyan
        case LogLevel::INFO:    return "\033[37m";  // White
        case LogLevel::WARNING: return "\033[33m";  // Yellow
        case LogLevel::ERROR:   return "\033[31m";  // Red
        case LogLevel::SUCCESS: return "\033[32m";  // Green
        default:                return "\033[37m";  // White
    }
}

std::string Logger::getResetCode() {
    return "\033[0m";
}

void Logger::log(LogLevel level, const std::string& message, const std::string& component) {
    if (level < currentLogLevel) {
        return;
    }
    
    std::string timestamp = getTimestamp();
    std::string levelStr = getLevelString(level);
    std::string componentStr = component.empty() ? "" : "[" + component + "] ";
    
    // Console output with colors
    if (enableConsoleOutput) {
        std::cout << getColorCode(level) 
                  << "[" << timestamp << "] [" << levelStr << "] " 
                  << componentStr << message 
                  << getResetCode() << std::endl;
    }
    
    // File output without colors
    if (enableFileOutput && logFile.is_open()) {
        logFile << "[" << timestamp << "] [" << levelStr << "] " 
                << componentStr << message << std::endl;
        logFile.flush();
    }
}

void Logger::debug(const std::string& message, const std::string& component) {
    log(LogLevel::DEBUG, message, component);
}

void Logger::info(const std::string& message, const std::string& component) {
    log(LogLevel::INFO, message, component);
}

void Logger::warning(const std::string& message, const std::string& component) {
    log(LogLevel::WARNING, message, component);
}

void Logger::error(const std::string& message, const std::string& component) {
    log(LogLevel::ERROR, message, component);
}

void Logger::success(const std::string& message, const std::string& component) {
    log(LogLevel::SUCCESS, message, component);
}

void Logger::logTransaction(const std::string& from, const std::string& to, double amount, const std::string& hash) {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << "Transaction: " << from << " → " << to << " (" << amount << " coins)";
    if (!hash.empty()) {
        ss << " [Hash: " << hash.substr(0, 8) << "...]";
    }
    log(LogLevel::INFO, ss.str(), "TRANSACTION");
}

void Logger::logBlockMined(int blockIndex, const std::string& hash, int transactionCount) {
    std::stringstream ss;
    ss << "Block #" << blockIndex << " mined successfully! "
       << "Transactions: " << transactionCount 
       << " [Hash: " << hash.substr(0, 8) << "...]";
    log(LogLevel::SUCCESS, ss.str(), "MINING");
}

void Logger::logBalance(const std::string& address, double balance) {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << "Balance for " << address << ": " << balance << " coins";
    log(LogLevel::INFO, ss.str(), "BALANCE");
}

void Logger::logSystemEvent(const std::string& event) {
    log(LogLevel::INFO, event, "SYSTEM");
}

void Logger::cleanup() {
    if (logFile.is_open()) {
        log(LogLevel::INFO, "Logger shutting down", "LOGGER");
        logFile.close();
    }
}

void Logger::printSeparator(char character, int length) {
    if (enableConsoleOutput) {
        std::cout << std::string(length, character) << std::endl;
    }
}

void Logger::printHeader(const std::string& title) {
    if (enableConsoleOutput) {
        printSeparator('=', 60);
        std::cout << "\033[1;36m";  // Bold cyan
        std::cout << "  " << title << std::endl;
        std::cout << "\033[0m";     // Reset
        printSeparator('=', 60);
    }
}

void Logger::printSubHeader(const std::string& subtitle) {
    if (enableConsoleOutput) {
        printSeparator('-', 40);
        std::cout << "\033[1;33m";  // Bold yellow
        std::cout << " " << subtitle << std::endl;
        std::cout << "\033[0m";     // Reset
        printSeparator('-', 40);
    }
}
