# Enhanced Logging System for AlgoChain

## Overview
The AlgoChain blockchain simulation now features a comprehensive logging system that provides:
- **Colored console output** with different colors for different log levels
- **Timestamped logs** with millisecond precision  
- **Component-based logging** to identify which part of the system generated each log
- **File-based logging** for persistent log storage
- **Multiple log levels** (DEBUG, INFO, WARNING, ERROR, SUCCESS)
- **Blockchain-specific logging methods** for transactions, blocks, and balances

## Features

### Log Levels
- **DEBUG** (Cyan): Detailed debugging information
- **INFO** (White): General information messages
- **WARNING** (Yellow): Warning messages for potential issues
- **ERROR** (Red): Error messages for failures
- **SUCCESS** (Green): Success messages for completed operations

### Components
Each log message can be tagged with a component identifier:
- **SYSTEM**: System-level events
- **BLOCKCHAIN**: Blockchain operations
- **TRANSACTION**: Transaction processing
- **MINING**: Block mining operations
- **GUI**: GUI-related events
- **CLI**: Command-line interface events
- **VALIDATION**: Blockchain validation
- **BALANCE**: Balance checking operations

### Sample Output
```
[2025-07-13 14:30:25.123] [INFO ] [SYSTEM] AlgoChain Logger initialized
[2025-07-13 14:30:25.156] [SUCC ] [BLOCKCHAIN] Genesis block created successfully!
[2025-07-13 14:30:25.234] [INFO ] [TRANSACTION] Transaction: Alice → Bob (100.00 coins) [Hash: a1b2c3d4...]
[2025-07-13 14:30:26.567] [INFO ] [MINING] Mining block #1 with 3 transactions...
[2025-07-13 14:30:27.890] [SUCC ] [MINING] Block #1 mined successfully! Transactions: 3 [Hash: x1y2z3w4...]
```

## Usage

### Basic Logging
```cpp
#include "logger.h"

// Initialize logger
Logger::init("myapp.log", LogLevel::INFO);
Logger::enableFile(true);

// Basic logging
Logger::info("Application started", "SYSTEM");
Logger::warning("Low disk space", "SYSTEM");
Logger::error("Database connection failed", "DATABASE");
Logger::success("Block mined successfully", "MINING");
Logger::debug("Variable X = 42", "DEBUG");
```

### Blockchain-Specific Logging
```cpp
// Log a transaction
Logger::logTransaction("Alice", "Bob", 100.0, "abc123def456");

// Log a mined block
Logger::logBlockMined(5, "xyz789abc123", 10);

// Log account balance
Logger::logBalance("Alice", 250.75);

// Log system events
Logger::logSystemEvent("Blockchain initialized");
```

### Formatted Headers and Separators
```cpp
// Print formatted headers
Logger::printHeader("Blockchain Statistics");
Logger::printSubHeader("Account Balances");

// Print separators
Logger::printSeparator('=', 60);  // 60 equal signs
Logger::printSeparator('-', 40);  // 40 dashes
```

### Convenience Macros
```cpp
// With component
LOG_INFO("Message", "COMPONENT");
LOG_ERROR("Error occurred", "SYSTEM");

// Without component  
LOG_I("Simple info message");
LOG_E("Simple error message");
```

## Configuration

### Log Levels
Set the minimum log level to control which messages are displayed:
```cpp
Logger::setLogLevel(LogLevel::WARNING);  // Only show WARNING, ERROR, and SUCCESS
```

### Enable/Disable Output
```cpp
Logger::enableConsole(true);   // Enable console output
Logger::enableFile(false);     // Disable file output
```

### File Logging
Log files are automatically created with timestamps and can be used for:
- Debugging issues
- Audit trails
- Performance analysis
- System monitoring

## Files Modified

### Core Logging Files
- `logger.h` - Header file with class definition and macros
- `logger.cpp` - Implementation with colored output and file handling

### Updated Applications
- `main_gui.cpp` - GUI application with enhanced logging
- `cli/main.cpp` - Console application with colored menus and better logging
- `blockchain.cpp` - Blockchain operations with detailed logging
- `transaction.cpp` - Transaction handling with improved display
- `gui.cpp` - GUI events with structured logging
- `merkle_tree.cpp` - Merkle tree operations with formatted output

## Color Support
The logging system automatically detects console capabilities and provides:
- **Colored output** on supported terminals
- **Plain text fallback** for unsupported environments
- **File logging without colors** for clean log files

## Benefits
1. **Better Debugging**: Easily identify issues with component tagging and log levels
2. **Professional Output**: Clean, colored, and well-formatted console output
3. **Audit Trail**: Persistent file logging for analysis and debugging
4. **Performance Monitoring**: Timestamp precision helps identify bottlenecks
5. **User Experience**: Clear, informative messages instead of plain cout statements
6. **Maintainability**: Centralized logging system makes it easy to modify output format

## Future Enhancements
- Log rotation for large log files
- Remote logging capabilities
- JSON-formatted logs for better parsing
- Performance metrics integration
- Configuration file support
