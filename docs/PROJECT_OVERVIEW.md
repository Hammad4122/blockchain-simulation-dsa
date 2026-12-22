# AlgoChain architecture

AlgoChain demonstrates one local ledger through a C++17 console and an SFML desktop client. The clients reuse the same engine code. Their running sessions are independent.

## Source map

| Files | Responsibility |
| --- | --- |
| [cli/main.cpp](../cli/main.cpp) | Numbered commands, balance lookup, validation and undo |
| [main_gui.cpp](../main_gui.cpp), [gui.cpp](../gui.cpp) | Desktop startup, demo transfers, events, views and settings |
| [blockchain.cpp](../blockchain.cpp) | Genesis, pending pool, balances, block assembly, chain validation and reversal |
| [transaction.cpp](../transaction.cpp) | Sender, receiver, amount, time and transaction hash |
| [block.cpp](../block.cpp) | Block fields, hash calculation, nonce search and local consistency checks |
| [merkle_tree.cpp](../merkle_tree.cpp) | Ordered transaction hashes and pairwise root construction |
| [logger.cpp](../logger.cpp) | Component events, severity filtering and output destinations |
| [CMakeLists.txt](../CMakeLists.txt) | Shared core library and separate console and GUI targets |

## One block from submission to reversal

1. The engine creates genesis and seeds the balance map. Accepted transfers enter a pending vector. Recorded balances stay unchanged until settlement.
2. Mining a nonempty pool adds a SYSTEM reward to MINER. The candidate takes the current chain length as its index and the last block hash as its link.
3. The Merkle tree groups adjacent hashes. An unpaired final node is reused. The block hash combines the index, previous hash, timestamp, root and nonce.
4. The search stops on a matching prefix or a time check above ten seconds. The engine can append after either outcome. It updates balances and clears the pool.
5. Undo reads the last block, reverses its movements, requeues non-SYSTEM entries and removes the last vector element. The separate historical stack retains copies of earlier tips. Its size does not indicate how many blocks can be undone.

## What validation covers

The engine iterates from block 1 onward, checking block hashes, reconstructed roots and predecessor links. It does not independently validate genesis, enforce the mining prefix or prove transaction membership. The tree's verify method is a placeholder. Hashing uses `std::hash`. The simulator has no distributed consensus, signatures or persistent ledger.

[Build](BUILD.md) · [Run the exercise](USER_GUIDE.md) · [Logging](LOGGING_README.md) · [Jira module map](../README.md#module-map)
