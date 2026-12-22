# AlgoChain: Blockchain Simulation - User Guide

## Table of Contents
1. [What is AlgoChain?](#what-is-algochain)
2. [How Blockchain Works](#how-blockchain-works)
3. [Getting Started](#getting-started)
4. [Feature Guide](#feature-guide)
5. [Understanding Mining & Difficulty](#understanding-mining--difficulty)
6. [Data Structures Used](#data-structures-used)
7. [Troubleshooting](#troubleshooting)

---

## What is AlgoChain?

AlgoChain is an educational blockchain simulation built in C++ that demonstrates core blockchain concepts including:
- **Proof of Work Mining**
- **Digital Transactions**
- **Merkle Trees**
- **Hash-based Security**
- **Decentralized Ledger**

The project includes both a **GUI interface** (using SFML) and a **Command Line Interface** for different user preferences.

---

## How Blockchain Works

### Basic Concepts

#### 1. **Blocks**
A block is a container that holds:
- **Index**: Position in the chain (0, 1, 2, ...)
- **Timestamp**: When the block was created
- **Previous Hash**: Hash of the previous block (creates the "chain")
- **Transactions**: List of financial transactions
- **Merkle Root**: Cryptographic summary of all transactions
- **Nonce**: Number used once (for mining)
- **Hash**: Unique fingerprint of the block

#### 2. **Transactions**
Each transaction contains:
- **From Address**: Sender's identifier
- **To Address**: Receiver's identifier  
- **Amount**: Value being transferred
- **Timestamp**: When transaction was created

#### 3. **Mining Process**
Mining is the process of:
1. Taking pending transactions from the pool
2. Creating a new block
3. Finding a valid nonce (Proof of Work)
4. Adding the block to the chain
5. Receiving a mining reward

#### 4. **Proof of Work**
The system requires miners to find a hash that starts with a certain number of zeros (difficulty). This:
- Prevents spam attacks
- Secures the network
- Controls block creation time

### The Chain Structure
```
Genesis Block → Block 1 → Block 2 → Block 3 → ...
     ↓             ↓         ↓         ↓
   Hash A      Hash B    Hash C    Hash D
               ↑           ↑         ↑
           Prev: A     Prev: B   Prev: C
```

---

## Getting Started

### Running the Application

#### GUI Version (Recommended)
1. Double-click `algochain_gui.exe`
2. The graphical interface will open
3. Navigate using the menu buttons

#### Console Version
1. Navigate to the `cli` folder
2. Double-click `algochain_console.exe`
3. Use the numbered menu options

### Initial Setup
- The blockchain starts with a **Genesis Block** (Block 0)
- Initial balances are provided for testing:
  - Zain: 1000 coins
  - Ali: 1000 coins
  - Usman: 1000 coins
  - SYSTEM: 1,000,000 coins (for mining rewards)

---

## Feature Guide

### 1. **Add Transaction**
**Purpose**: Create a new transaction to transfer coins between addresses.

**How to Use**:
- **GUI**: Click "Add Transaction" → Fill in sender, receiver, amount → Submit
- **CLI**: Choose option 1 → Enter sender address → Enter receiver address → Enter amount

**Important Notes**:
- Sender must have sufficient balance
- Transactions go to the "Transaction Pool" first
- Transactions are confirmed only after mining

**Example**:
```
From: Zain
To: Ali  
Amount: 50
```

### 2. **Mine Block**
**Purpose**: Process pending transactions and add them to the blockchain.

**How to Use**:
- **GUI**: Click "Mine Block" → Wait for mining to complete
- **CLI**: Choose option 2 → Wait for completion

**What Happens**:
1. All pending transactions are collected
2. A mining reward transaction is added (SYSTEM → MINER)
3. Proof of work algorithm runs (finding valid nonce)
4. New block is added to the chain
5. Transaction pool is cleared
6. Balances are updated

**Mining Rewards**: Default is 10 coins per block

### 3. **View Blockchain**
**Purpose**: Display all blocks in the chain with their details.

**How to Use**:
- **GUI**: Click "View Blockchain" → Scroll through blocks
- **CLI**: Choose option 3

**Information Displayed**:
- Block index and timestamp
- Previous hash and current hash
- All transactions in the block
- Merkle root
- Mining nonce

### 4. **View Transaction Pool**
**Purpose**: See all pending transactions waiting to be mined.

**How to Use**:
- **GUI**: Click "View Transactions"
- **CLI**: Choose option 5

**Information Shown**:
- Number of pending transactions
- Details of each transaction
- Transaction timestamps

### 5. **Check Balance**
**Purpose**: View the current balance of any address.

**How to Use**:
- **GUI**: Click "Check Balance" → Enter address
- **CLI**: Choose option 6 → Enter address

**Balance Calculation**:
- Starts with initial balance (if any)
- Adds received amounts
- Subtracts sent amounts
- Updates after each mined block

### 6. **Blockchain Validation**
**Purpose**: Verify the integrity of the entire blockchain.

**How to Use**:
- **CLI**: Choose option 4
- **GUI**: Check statistics panel

**Validation Checks**:
- Each block's hash is correct
- Previous hash links are valid
- Block sequence is maintained
- No tampering detected

### 7. **Undo Last Block**
**Purpose**: Remove the most recently mined block and restore previous state.

**How to Use**:
- **CLI**: Choose option 7

**What Happens**:
- Last block is removed from chain
- Transactions are returned to pool (except mining reward)
- Balances are reverted
- Cannot undo Genesis Block

**Use Cases**:
- Testing different scenarios
- Correcting mistakes
- Educational demonstrations

### 8. **View Statistics**
**Purpose**: Get comprehensive information about the blockchain state.

**How to Use**:
- **GUI**: Click "Statistics"
- **CLI**: Choose option 8

**Statistics Include**:
- Total number of blocks
- Current mining difficulty
- Mining reward amount
- Total transactions processed
- Account balances
- Blockchain validity status
- Undo stack size

---

## Understanding Mining & Difficulty

### Difficulty Levels
The mining difficulty determines how hard it is to mine a block:

| Difficulty | Required Hash Pattern | Approximate Time |
|------------|----------------------|------------------|
| 1          | 0xxxxxxxx...         | ~Instant         |
| 2          | 00xxxxxxx...         | ~Few seconds     |
| 3          | 000xxxxxx...         | ~30 seconds      |
| 4          | 0000xxxxx...         | ~Few minutes     |
| 5+         | 00000xxxx...         | ~Very long       |

### Changing Difficulty
**Programmatically** (in code):
```cpp
blockchain.setDifficulty(3);  // Set to difficulty 3
```

**Default**: The system starts with difficulty 1 for fast demonstration.

### Mining Process Explained
1. **Collect Transactions**: Gather all pending transactions
2. **Create Block**: Form new block with transactions and metadata
3. **Start Mining**: Begin searching for valid nonce
4. **Hash Generation**: Repeatedly calculate block hash with different nonce values
5. **Check Difficulty**: Verify if hash meets difficulty requirement (starts with required zeros)
6. **Success**: When valid hash found, block is added to chain

**Example Mining Output**:
```
Mining block 3...
Nonce: 50000, Hash: 12a4f5b8c9...
Nonce: 100000, Hash: 98f2e1d6a7...
Nonce: 150000, Hash: 000a1b2c3d...  ← Valid! (starts with 000)
Block 3 mined successfully!
```

---

## Data Structures Used

### 1. **Vector (Dynamic Array)**
- **Usage**: Storing the blockchain as a sequence of blocks
- **Why**: Provides sequential access and dynamic sizing
- **Location**: `vector<Block> chain`

### 2. **Hash Map (Unordered Map)**
- **Usage**: Storing account balances for O(1) lookup
- **Why**: Fast balance queries and updates
- **Location**: `unordered_map<string, double> balances`

### 3. **Stack (LIFO)**
- **Usage**: Implementing undo functionality
- **Why**: Last mined block should be first to undo
- **Location**: `stack<Block> undoStack`

### 4. **Merkle Tree**
- **Usage**: Efficiently summarizing transactions in a block
- **Why**: Cryptographic integrity and efficient verification
- **Implementation**: Binary tree with hash nodes

### Data Structure Benefits:
- **Linked List Simulation**: Vector provides O(1) append for new blocks
- **Hash Table**: O(1) balance lookups instead of O(n) searching
- **Stack**: Efficient undo operations with O(1) push/pop
- **Merkle Tree**: O(log n) transaction verification

---

## Troubleshooting

### Common Issues

#### **"Insufficient Balance" Error**
**Problem**: Trying to send more coins than available
**Solution**: 
- Check current balance first
- Ensure you have enough coins
- Mine some blocks to earn mining rewards

#### **"No Transactions to Mine" Message**
**Problem**: Attempting to mine with empty transaction pool
**Solution**: Add some transactions first before mining

#### **Mining Takes Too Long**
**Problem**: High difficulty causing slow mining
**Solution**: 
- Reduce difficulty setting
- Use difficulty 1-2 for testing
- Check if GUI has 10-second timeout

#### **"Cannot Undo Genesis Block" Error**
**Problem**: Trying to undo the first block
**Solution**: Genesis block cannot be undone as it's the foundation

#### **GUI Not Responding During Mining**
**Problem**: High difficulty blocking the interface
**Solution**: 
- GUI has built-in 10-second timeout
- Wait for timeout or reduce difficulty
- Use console version for high-difficulty mining

### Best Practices

1. **Start Simple**: Use difficulty 1-2 for learning
2. **Check Balances**: Always verify sufficient funds before transactions
3. **Mine Regularly**: Process transactions by mining blocks
4. **Validate Chain**: Periodically check blockchain integrity
5. **Use Undo Wisely**: Undo feature is for testing/education only

### Performance Notes

- **GUI Version**: Best for visualization and learning
- **Console Version**: Better for high-difficulty mining
- **Memory Usage**: Grows with blockchain length
- **Mining Time**: Exponentially increases with difficulty

---

## Educational Value

This blockchain simulation demonstrates:

### **Computer Science Concepts**:
- Hash functions and cryptography
- Data structures (vectors, maps, stacks, trees)
- Algorithms (proof of work, validation)
- Object-oriented programming

### **Blockchain Technology**:
- Decentralized ledger systems
- Consensus mechanisms
- Transaction validation
- Network security principles

### **Real-World Applications**:
- Cryptocurrency systems
- Supply chain tracking
- Digital identity verification
- Smart contracts foundation

---

## Technical Specifications

### **Dependencies**:
- SFML 2.5+ (for GUI)
- C++11 or later
- Windows OS (current build)

### **File Structure**:
```
AlgoChain/
├── main_gui.cpp          # GUI entry point
├── blockchain.h/.cpp     # Core blockchain logic
├── block.h/.cpp          # Block implementation
├── transaction.h/.cpp    # Transaction handling
├── merkle_tree.h/.cpp    # Merkle tree implementation
├── gui.h/.cpp            # SFML GUI interface
├── cli/main.cpp          # Console interface
└── SFML/                 # Graphics library
```

### **Key Algorithms**:
- **SHA-256 Simulation**: Simple hash function for demonstration
- **Proof of Work**: Nonce-finding algorithm
- **Merkle Tree**: Binary tree hash construction
- **Balance Calculation**: Transaction-based accounting

---

## Conclusion

AlgoChain provides a hands-on learning experience for understanding blockchain technology. Whether you're a student learning data structures or someone curious about cryptocurrency, this simulation offers practical insights into how blockchain systems work.

**Remember**: This is an educational tool. Real blockchains involve network protocols, advanced cryptography, and distributed consensus mechanisms beyond this simulation's scope.

**Happy Learning!** 🚀⛓️

---

*For questions or issues, refer to the source code comments or experiment with different settings to understand the system better.*
