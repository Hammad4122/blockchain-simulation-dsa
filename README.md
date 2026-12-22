# AlgoChain - Blockchain Simulation with GUI

A comprehensive blockchain simulation project implementing core data structures and algorithms, featuring both console and modern GUI interfaces with professional logging system.

## 🎯 Features

### Core Blockchain Features
- **Block Structure**: Linked list implementation using vectors
- **Transaction Management**: Hash map for balance tracking
- **Mining**: Proof of Work algorithm with adjustable difficulty
- **Validation**: Complete blockchain integrity verification
- **Merkle Tree**: Efficient transaction verification
- **Undo Functionality**: Stack-based block reversal
- **Transaction Pool**: Queue management for pending transactions
- **Enhanced Logging**: Professional logging system with timestamps and colors

### User Interfaces
- **Console Interface**: Enhanced CLI with colored output and professional logging
- **GUI Interface**: Modern SFML-based graphical interface with animations

## 📚 Documentation

All detailed documentation has been organized in the `docs/` folder:
- **[Build Instructions](docs/BUILD.md)** - How to compile and build the project
- **[User Guide](docs/USER_GUIDE.md)** - Complete usage instructions for both interfaces
- **[Logging System](docs/LOGGING_README.md)** - Enhanced logging features and usage
- **[Project Overview](docs/PROJECT_OVERVIEW.md)** - Detailed project structure and features
- **[Settings Implementation](docs/SETTINGS_IMPLEMENTATION.md)** - Configuration and settings

## 🚀 Quick Start

### Build Applications
```bash
# GUI Application
g++ -I"SFML/include" -L"SFML/lib" main_gui.cpp gui.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -lsfml-graphics -lsfml-window -lsfml-system -o algochain_gui.exe

# CLI Application  
g++ cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o cli/algochain_console.exe
```

### Run Applications
```bash
# Launch GUI
./algochain_gui.exe

# Launch CLI
./cli/algochain_console.exe
```

## 🧠 Data Structures & Algorithms

### Data Structures Used
1. **Vector (Dynamic Array)**: For storing the blockchain
2. **Unordered Map (Hash Table)**: For tracking address balances
3. **Stack**: For undo functionality
4. **Queue**: For transaction pool management
5. **Binary Tree**: Merkle tree implementation

### Algorithms Implemented
1. **Hashing**: SHA-256 for block and transaction hashes
2. **Proof of Work**: Mining algorithm with nonce finding
3. **Tree Traversal**: Merkle tree construction and verification
4. **Search**: Balance lookup in hash map
5. **Validation**: Recursive chain validation

## � Quick Start

### Console Version (Immediate Use)
```bash
# Compile
g++ -std=c++17 -Wall -Wextra -o cli\algochain_console.exe blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp cli\main.cpp

# Run
.\cli\algochain_console.exe
```

### GUI Version (Requires SFML)
```bash
# Install SFML first (see SFML Setup below)
# Compile
g++ -std=c++17 -Wall -Wextra -I./SFML/include -L./SFML/lib -o algochain_gui.exe blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp gui.cpp main_gui.cpp -lsfml-graphics -lsfml-window -lsfml-system

# Run
.\algochain_gui.exe
```

## 🖥️ SFML Setup (For GUI)

### Download SFML
1. Go to [SFML Downloads](https://www.sfml-dev.org/download.php)
2. Download "GCC 7.3.0 MinGW (SEH) - 64-bit"
3. Extract to `./SFML/` directory

### Required Structure
```
DSA/
├── SFML/
│   ├── bin/           # DLL files
│   ├── include/       # Header files
│   │   └── SFML/
│   └── lib/           # Library files
├── gui.h/cpp          # GUI implementation
└── ... (other files)
```

### Copy Runtime DLLs
Copy these files from `SFML/bin/` to your project directory:
- `sfml-graphics-2.dll`
- `sfml-window-2.dll`
- `sfml-system-2.dll`

## 📱 Usage

### Console Interface
Interactive menu with options:
1. **Add Transaction**: Create transactions between addresses
2. **Mine Block**: Process pending transactions into new block
3. **Display Blockchain**: View the entire blockchain
4. **Validate Blockchain**: Check blockchain integrity
5. **Display Transaction Pool**: View pending transactions
6. **Display Balance**: Check balance for an address
7. **Undo Last Block**: Remove the most recent block
8. **Display Statistics**: View blockchain statistics

### GUI Interface
- **Modern Design**: Professional interface with animations
- **Interactive Controls**: Mouse and keyboard input
- **Visual Blockchain Explorer**: Scrollable block visualization
- **Real-time Feedback**: Status messages and mining animations
- **Transaction Management**: Easy form-based transaction creation

## 📁 Project Structure

```
DSA/
├── Core Blockchain Files
│   ├── blockchain.h/cpp      # Main blockchain implementation
│   ├── block.h/cpp          # Block structure and mining
│   ├── transaction.h/cpp    # Transaction handling
│   └── merkle_tree.h/cpp    # Merkle tree implementation
├── Interface Files
│   ├── cli/
│   │   ├── main.cpp         # Console application
│   │   └── algochain_console.exe # Console executable
│   ├── gui.h/cpp            # GUI implementation
│   └── main_gui.cpp         # GUI application entry
├── Runtime Files
│   ├── algochain_gui.exe     # GUI executable
│   └── *.dll                 # SFML runtime libraries
└── Documentation
    └── README.md             # This file
```

## 🎮 GUI Controls

- **Mouse**: Click buttons and input fields
- **Keyboard**: Type in active input fields
- **Enter**: Submit forms
- **Escape**: Return to main menu
- **Mouse Wheel**: Scroll in blockchain explorer
- **Backspace**: Delete characters in input fields
- **Exit Button**: Close the application from main menu

## 📊 Educational Value

This project demonstrates:
- **Time Complexity**: O(1) hash lookups, O(n) chain validation
- **Space Complexity**: O(n) for blockchain storage
- **Algorithm Design**: Proof of work, hash functions
- **Data Structure Selection**: Appropriate structure for each use case
- **GUI Programming**: Modern interface development with SFML
- **Software Architecture**: Clean separation of concerns

## 🔧 Troubleshooting

### SFML Issues
- **Headers not found**: Ensure SFML is in `./SFML/include/SFML/`
- **Linking errors**: Check library files are in `./SFML/lib/`
- **DLL errors**: Copy required DLLs to project directory
- **Font warnings**: Non-critical, GUI works with default font

### Alternative
If SFML setup is challenging, the console version provides identical functionality without any dependencies.

## 🚀 Future Enhancements

- Network simulation with multiple nodes
- Smart contract functionality
- Database persistence
- Advanced cryptographic features
- Web-based interface
- Mobile application

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 🎓 Learning Outcomes

By working with this project, you'll understand:
- Blockchain technology fundamentals
- Practical application of data structures and algorithms
- Modern C++ programming practices
- GUI development with SFML
- Software engineering principles
- Cryptographic concepts and implementation

---

**AlgoChain** - Experience blockchain technology through both command-line and modern graphical interfaces!

## 📁 Project Structure

```
DSA/
├── main.cpp           # Main application with user interface
├── blockchain.h       # Blockchain class declaration
├── blockchain.cpp     # Blockchain implementation
├── block.h           # Block class declaration
├── block.cpp         # Block implementation
├── transaction.h     # Transaction class declaration
├── transaction.cpp   # Transaction implementation
├── merkle_tree.h     # Merkle Tree class declaration
├── merkle_tree.cpp   # Merkle Tree implementation
├── Makefile          # Build configuration
└── README.md         # This file
```

## 🚀 Features

### Core Blockchain Features
- **Genesis Block Creation**: Automatic initialization
- **Transaction Processing**: Add and validate transactions
- **Block Mining**: Proof-of-work simulation with adjustable difficulty
- **Chain Validation**: Verify blockchain integrity
- **Balance Management**: Track account balances

### Advanced Features
- **Merkle Tree Integration**: Efficient transaction verification
- **Undo Functionality**: Revert last mined block using stack
- **Mining Rewards**: Incentive system for miners
- **Transaction Pool**: Pending transaction management
- **Real-time Statistics**: Comprehensive blockchain metrics

## 🛠️ Compilation and Usage

### Compilation
```bash
# Using provided Makefile
make

# Or compile manually
g++ -std=c++17 -Wall -Wextra -O2 *.cpp -o algochain
```

### Running the Application
```bash
./algochain
```

## 📖 Usage Guide

### Menu Options
1. **Add Transaction**: Create new transactions between addresses
2. **Mine Block**: Process pending transactions and add new block
3. **Display Blockchain**: View complete blockchain structure
4. **Validate Blockchain**: Check blockchain integrity
5. **Display Transaction Pool**: Show pending transactions
6. **Display Balance**: Check account balance for any address
7. **Undo Last Block**: Revert the most recent block
8. **Display Statistics**: View comprehensive blockchain metrics
9. **Exit**: Close the application

### Example Usage Flow
1. Start the application
2. Add some transactions using option 1
3. Mine a block using option 2
4. View the blockchain using option 3
5. Check balances using option 6

## 🧮 Algorithm Complexity

### Time Complexities
- **Add Transaction**: O(1)
- **Mine Block**: O(n * d) where n = transactions, d = difficulty
- **Validate Chain**: O(n * m) where n = blocks, m = transactions per block
- **Get Balance**: O(1) average case
- **Undo Block**: O(n) where n = transactions in block

### Space Complexities
- **Blockchain Storage**: O(n * m) where n = blocks, m = transactions
- **Balance Map**: O(u) where u = unique addresses
- **Undo Stack**: O(k) where k = number of undoable blocks
- **Merkle Tree**: O(n) where n = number of transactions

## 🔐 Security Features

### Hash-based Security
- Each block contains a hash of all its contents
- Tampering with any data changes the hash
- Chain validation detects inconsistencies

### Merkle Tree Verification
- Efficient verification of transaction inclusion
- Tamper-evident data structure
- Reduces verification complexity

### Balance Validation
- Prevents double-spending
- Validates sufficient funds before transactions
- Maintains accurate account states

## 📚 Learning Objectives

This project demonstrates:

1. **Linked List Operations**: Chain traversal and validation
2. **Hash Table Usage**: Efficient key-value storage and retrieval
3. **Tree Algorithms**: Binary tree construction and traversal
4. **Stack Operations**: LIFO operations for undo functionality
5. **Cryptographic Concepts**: Hash functions and digital signatures
6. **Object-Oriented Design**: Class hierarchies and encapsulation

## 🔧 Customization

### Adjustable Parameters
- **Mining Difficulty**: Change the number of leading zeros required
- **Mining Reward**: Modify the reward for successful mining
- **Block Size**: Adjust maximum transactions per block

### Extension Ideas
- Implement actual SHA-256 hashing
- Add digital signatures for transactions
- Implement a consensus mechanism
- Add network simulation
- Implement smart contracts

## 🐛 Troubleshooting

### Common Issues
- **Compilation Errors**: Ensure C++17 support
- **Mining Too Slow**: Reduce difficulty level
- **Memory Issues**: Monitor large blockchain growth

### Performance Tips
- Keep difficulty low for testing (2-3)
- Limit transaction pool size for better performance
- Use appropriate data types for large numbers

## 📋 Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- Standard C++ libraries
- Windows/Linux/macOS compatible

## 🤝 Contributing

Feel free to contribute by:
- Adding new features
- Improving algorithm efficiency
- Enhancing security measures
- Adding documentation
- Reporting bugs

---