# 🔗 AlgoChain - Blockchain Simulation Project

## 📁 Project Structure

```
DSA/
├── 📱 GUI Application
│   ├── main_gui.cpp          # GUI application entry point
│   ├── gui.cpp/.h            # GUI implementation with SFML
│   └── algochain_gui.exe     # Compiled GUI application
│
├── 💻 CLI Application  
│   ├── cli/main.cpp          # Console application
│   └── cli/algochain_console.exe # Compiled CLI application
│
├── 🔧 Core Blockchain Components
│   ├── blockchain.cpp/.h     # Main blockchain implementation
│   ├── block.cpp/.h          # Block structure and mining
│   ├── transaction.cpp/.h    # Transaction handling
│   └── merkle_tree.cpp/.h    # Merkle tree implementation
│
├── 📝 Enhanced Logging System
│   ├── logger.cpp/.h         # Professional logging with colors & timestamps
│   └── LOGGING_README.md     # Logging system documentation
│
├── 🎮 SFML Graphics Library
│   ├── SFML/                 # Graphics library for GUI
│   ├── sfml-*.dll           # Required DLL files
│   └── ARIAL.TTF            # Font file
│
└── 📚 Documentation
    ├── README.md             # Main project documentation
    ├── BUILD.md              # Build instructions
    ├── USER_GUIDE.md         # User guide
    └── SETTINGS_IMPLEMENTATION.md # Settings documentation
```

## ✨ Key Features

### 🎨 Enhanced Logging System
- **Colored console output** with timestamps
- **Component-based logging** (BLOCKCHAIN, MINING, GUI, etc.)
- **Multiple log levels** (DEBUG, INFO, WARNING, ERROR, SUCCESS)
- **File logging** for persistent storage

### 🖥️ Dual Interface
- **GUI Application**: Beautiful SFML-based graphical interface
- **CLI Application**: Enhanced console interface with colored menus

### ⛓️ Blockchain Features
- **Block mining** with configurable difficulty
- **Transaction pool** management
- **Merkle tree** implementation
- **Balance tracking** and validation
- **Undo functionality** for blocks
- **Blockchain validation**

## 🚀 Quick Start

### Build Applications
```powershell
# GUI Application
g++ -I"SFML/include" -L"SFML/lib" main_gui.cpp gui.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -lsfml-graphics -lsfml-window -lsfml-system -o algochain_gui.exe

# CLI Application  
g++ cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o cli/algochain_console.exe
```

### Run Applications
```powershell
# Launch GUI
.\algochain_gui.exe

# Launch CLI
.\cli\algochain_console.exe
```

## 📊 Sample Output

### CLI Interface
```
============================================================
  Welcome to AlgoChain - Blockchain Simulation!
============================================================
[2025-07-13 09:04:25.389] [SUCC] [BLOCKCHAIN] Genesis block created successfully!
=============================================
    AlgoChain: Blockchain Simulation
=============================================
 [1] Add Transaction
 [2] Mine Block
 [3] Display Blockchain
 [4] Validate Blockchain
 [5] Display Transaction Pool
 [6] Display Balance
 [7] Undo Last Block
 [8] Display Statistics
 [9] Exit
```

### Enhanced Logging
```
[2025-07-13 14:30:25.156] [SUCC] [BLOCKCHAIN] Genesis block created successfully!
[2025-07-13 14:30:25.234] [INFO] [TRANSACTION] Transaction: Alice → Bob (100.00 coins) [Hash: a1b2c3d4...]
[2025-07-13 14:30:26.567] [INFO] [MINING] Mining block #1 with 3 transactions...
[2025-07-13 14:30:27.890] [SUCC] [MINING] Block #1 mined successfully! Transactions: 3 [Hash: x1y2z3w4...]
```

## 🎯 Clean & Organized

The project is now clean and organized with:
- ✅ No demo files or temporary files
- ✅ Professional logging system
- ✅ Clear directory structure  
- ✅ Comprehensive documentation
- ✅ Easy build process
- ✅ Both GUI and CLI interfaces working perfectly
