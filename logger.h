#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <sstream>

enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARNING = 2,
    ERROR = 3,
    SUCCESS = 4
};

class Logger {
private:
    static LogLevel currentLogLevel;
    static bool enableConsoleOutput;
    static bool enableFileOutput;
    static std::ofstream logFile;
    static std::string getTimestamp();
    static std::string getLevelString(LogLevel level);
    static std::string getColorCode(LogLevel level);
    static std::string getResetCode();

public:
    static void init(const std::string& filename = "algochain.log", LogLevel level = LogLevel::INFO);
    static void setLogLevel(LogLevel level);
    static void enableConsole(bool enable);
    static void enableFile(bool enable);
    
    static void log(LogLevel level, const std::string& message, const std::string& component = "");
    static void debug(const std::string& message, const std::string& component = "");
    static void info(const std::string& message, const std::string& component = "");
    static void warning(const std::string& message, const std::string& component = "");
    static void error(const std::string& message, const std::string& component = "");
    static void success(const std::string& message, const std::string& component = "");
    
    // Blockchain specific logging methods
    static void logTransaction(const std::string& from, const std::string& to, double amount, const std::string& hash = "");
    static void logBlockMined(int blockIndex, const std::string& hash, int transactionCount);
    static void logBalance(const std::string& address, double balance);
    static void logSystemEvent(const std::string& event);
    
    static void cleanup();
    
    // Utility methods for formatted output
    static void printSeparator(char character = '=', int length = 60);
    static void printHeader(const std::string& title);
    static void printSubHeader(const std::string& subtitle);
};

// Macros for easier logging
#define LOG_DEBUG(msg, comp) Logger::debug(msg, comp)
#define LOG_INFO(msg, comp) Logger::info(msg, comp)
#define LOG_WARNING(msg, comp) Logger::warning(msg, comp)
#define LOG_ERROR(msg, comp) Logger::error(msg, comp)
#define LOG_SUCCESS(msg, comp) Logger::success(msg, comp)

// Simple macros without component
#define LOG_D(msg) Logger::debug(msg)
#define LOG_I(msg) Logger::info(msg)
#define LOG_W(msg) Logger::warning(msg)
#define LOG_E(msg) Logger::error(msg)
#define LOG_S(msg) Logger::success(msg)

#endif
