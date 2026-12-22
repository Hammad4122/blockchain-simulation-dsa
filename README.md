# AlgoChain

Explore a blockchain one transfer at a time. AlgoChain is a C++17 teaching simulator with a console and an SFML desktop interface. Queue a payment, mine a block, inspect the balances and undo the block to see which changes survive.

**Project team** · Muhammad Hammad Ateeq and Muhammad Shayan Chaudhary · 2026

[Build](#build-and-run) · [Demo](#try-a-transfer) · [Contributions](#team-contributions) · [Jira map](#module-map) · [Documentation](#documentation)

## Build and run

### Console with GCC

From the repository root, use a C++17 compiler. The standalone console build needs no SFML installation.

```sh
g++ -std=c++17 cli/main.cpp blockchain.cpp block.cpp transaction.cpp merkle_tree.cpp logger.cpp -o algochain_console
./algochain_console
```

On Windows, run `.\algochain_console.exe` in PowerShell. If the program cannot find the MinGW runtime, add your compiler's bin directory to PATH or build with `-static` on MinGW.

### Windows desktop and console

The [Windows preset](CMakePresets.json) expects WinLibs GCC and Ninja under `C:/winlibs/mingw64/bin`. Use CMake 3.21 or newer for preset schema 3 and the bundled SFML 2.6 libraries. See the [build guide](docs/BUILD.md) for VS Code setup.

```powershell
cmake --preset windows
cmake --build --preset windows
Set-Location build
.\algochain_gui.exe
```

Run `.\algochain_console.exe` from the same build directory for the console. Each process starts a separate in-memory ledger. The GUI adds two demo transfers at startup and offers mining settings. Use the console for undo.

## Try a transfer

Start a fresh console session. Choose **1** and enter `Zain`, `Ali` and `50` at the prompts. Choose **5** to inspect the pool and **6** to look up a balance. Names are case-sensitive.

| Action | Blocks | Pending | Zain | Ali | MINER | SYSTEM |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Start | 1 | 0 | 1,000 | 1,000 | 0 | 1,000,000 |
| Queue 50 | 1 | 1 | 1,000 | 1,000 | 0 | 1,000,000 |
| **2** Mine | 2 | 0 | 950 | 1,050 | 10 | 999,990 |
| **7** Undo | 1 | 1 | 1,000 | 1,000 | 0 | 1,000,000 |

After mining, choose **3** to inspect the transfer and the separate reward, **4** to check the chain and **8** for statistics. Undo reverses both balance changes and returns the ordinary transfer to the pool. Genesis cannot be removed. Choose **9** to exit and discard the session.

## How the ledger works

- **Storage.** Separate vectors hold blocks and pending transfers. An unordered map tracks balances. Undo reads the last active block and removes it with `pop_back()`. The stack records earlier block copies and does not drive undo.
- **Merkle root.** The tree combines adjacent transaction hashes in order and reuses the final node when a level has an odd count. The block includes the resulting root and its predecessor's hash.
- **Mining.** The engine varies a nonce to seek a leading-zero prefix. Defaults are difficulty 1 and a 10-coin reward. A candidate can still be appended after the roughly ten-second timeout.
- **Validation.** Starting after genesis, the engine checks block hashes, rebuilt roots and predecessor links. A valid structure does not guarantee that the mining target was met.

This is a local simulation. It uses `std::hash`, has no distributed consensus or signed payments, and does not reserve funds for pending transfers. Merkle inclusion-proof verification is a stub. Use simulated funds only.

## Team contributions

The breakdown reflects Jira assignments and ticket status on 22 December 2026. Epic leads coordinate a wider area that can include stories assigned to either teammate. Git commits and reviews record individual changes.

### Muhammad Hammad Ateeq

- **Completed stories:** block and genesis models, chain linkage, block hashing, transaction creation, pending-pool validation, mining and the console interface.
- **Epic assignments:** [BS-1](https://student-team-kf5ulsrq.atlassian.net/browse/BS-1) Core Blockchain Development (Done) · [BS-3](https://student-team-kf5ulsrq.atlassian.net/browse/BS-3) Mining and Chain Integrity (Done) · [BS-5](https://student-team-kf5ulsrq.atlassian.net/browse/BS-5) User Interfaces: CLI and SFML GUI (In Progress).
- **In progress:** build, settings and usage documentation. The setup and user-guide subtasks remain To Do.

### Muhammad Shayan Chaudhary

- **Completed stories:** ledger display and statistics, balance tracking, mining settings, integrity checks, undo, Merkle construction, data structures and the SFML interface.
- **Epic assignments:** [BS-2](https://student-team-kf5ulsrq.atlassian.net/browse/BS-2) Transaction Management (Done) · [BS-4](https://student-team-kf5ulsrq.atlassian.net/browse/BS-4) Merkle Tree and DSA (Done) · [BS-6](https://student-team-kf5ulsrq.atlassian.net/browse/BS-6) Logging, Workflow Review and Documentation (To Do).
- **In progress:** component logging. Timestamp formatting and output-destination subtasks remain To Do in Jira even though logger code is present.

## Module map

Each row links a story to its primary files and subtasks. Jira links require project access.

| Story | Responsibility | Assignee | Main files | Subtasks | Story status |
| --- | --- | --- | --- | --- | --- |
| [BS-7](https://student-team-kf5ulsrq.atlassian.net/browse/BS-7) | Create the Block model and genesis block | Hammad | [block.cpp](block.cpp) | [BS-23](https://student-team-kf5ulsrq.atlassian.net/browse/BS-23), [BS-24](https://student-team-kf5ulsrq.atlassian.net/browse/BS-24) | Done |
| [BS-8](https://student-team-kf5ulsrq.atlassian.net/browse/BS-8) | Store and link blocks in the blockchain | Hammad | [blockchain.cpp](blockchain.cpp) | [BS-25](https://student-team-kf5ulsrq.atlassian.net/browse/BS-25), [BS-26](https://student-team-kf5ulsrq.atlassian.net/browse/BS-26) | Done |
| [BS-9](https://student-team-kf5ulsrq.atlassian.net/browse/BS-9) | Calculate block hashes | Hammad | [block.cpp](block.cpp) | [BS-27](https://student-team-kf5ulsrq.atlassian.net/browse/BS-27), [BS-28](https://student-team-kf5ulsrq.atlassian.net/browse/BS-28) | Done |
| [BS-10](https://student-team-kf5ulsrq.atlassian.net/browse/BS-10) | Initialize and display the blockchain | Shayan | [blockchain.cpp](blockchain.cpp) | [BS-29](https://student-team-kf5ulsrq.atlassian.net/browse/BS-29), [BS-30](https://student-team-kf5ulsrq.atlassian.net/browse/BS-30) | Done |
| [BS-11](https://student-team-kf5ulsrq.atlassian.net/browse/BS-11) | Create transactions between addresses | Hammad | [transaction.cpp](transaction.cpp) | [BS-31](https://student-team-kf5ulsrq.atlassian.net/browse/BS-31), [BS-32](https://student-team-kf5ulsrq.atlassian.net/browse/BS-32) | Done |
| [BS-12](https://student-team-kf5ulsrq.atlassian.net/browse/BS-12) | Validate and queue pending transactions | Hammad | [blockchain.cpp](blockchain.cpp) | [BS-33](https://student-team-kf5ulsrq.atlassian.net/browse/BS-33), [BS-34](https://student-team-kf5ulsrq.atlassian.net/browse/BS-34) | Done |
| [BS-13](https://student-team-kf5ulsrq.atlassian.net/browse/BS-13) | Track account balances | Shayan | [blockchain.cpp](blockchain.cpp) | [BS-35](https://student-team-kf5ulsrq.atlassian.net/browse/BS-35), [BS-36](https://student-team-kf5ulsrq.atlassian.net/browse/BS-36) | Done |
| [BS-14](https://student-team-kf5ulsrq.atlassian.net/browse/BS-14) | Mine blocks using Proof of Work | Hammad | [block.cpp](block.cpp), [blockchain.cpp](blockchain.cpp) | [BS-37](https://student-team-kf5ulsrq.atlassian.net/browse/BS-37), [BS-38](https://student-team-kf5ulsrq.atlassian.net/browse/BS-38) | Done |
| [BS-15](https://student-team-kf5ulsrq.atlassian.net/browse/BS-15) | Configure mining difficulty and reward | Shayan | [blockchain.cpp](blockchain.cpp), [gui.cpp](gui.cpp) | [BS-39](https://student-team-kf5ulsrq.atlassian.net/browse/BS-39), [BS-40](https://student-team-kf5ulsrq.atlassian.net/browse/BS-40) | Done |
| [BS-16](https://student-team-kf5ulsrq.atlassian.net/browse/BS-16) | Validate chain integrity and undo the latest block | Shayan | [blockchain.cpp](blockchain.cpp), [block.cpp](block.cpp) | [BS-41](https://student-team-kf5ulsrq.atlassian.net/browse/BS-41), [BS-42](https://student-team-kf5ulsrq.atlassian.net/browse/BS-42) | Done |
| [BS-17](https://student-team-kf5ulsrq.atlassian.net/browse/BS-17) | Construct a Merkle tree from transactions | Shayan | [merkle_tree.cpp](merkle_tree.cpp) | [BS-43](https://student-team-kf5ulsrq.atlassian.net/browse/BS-43), [BS-44](https://student-team-kf5ulsrq.atlassian.net/browse/BS-44) | Done |
| [BS-18](https://student-team-kf5ulsrq.atlassian.net/browse/BS-18) | Apply data structures to blockchain operations | Shayan | [blockchain.h](blockchain.h), [merkle_tree.h](merkle_tree.h) | [BS-45](https://student-team-kf5ulsrq.atlassian.net/browse/BS-45), [BS-46](https://student-team-kf5ulsrq.atlassian.net/browse/BS-46) | Done |
| [BS-19](https://student-team-kf5ulsrq.atlassian.net/browse/BS-19) | Provide an interactive console interface | Hammad | [cli/main.cpp](cli/main.cpp) | [BS-47](https://student-team-kf5ulsrq.atlassian.net/browse/BS-47), [BS-48](https://student-team-kf5ulsrq.atlassian.net/browse/BS-48) | Done |
| [BS-20](https://student-team-kf5ulsrq.atlassian.net/browse/BS-20) | Build the SFML graphical interface | Shayan | [main_gui.cpp](main_gui.cpp), [gui.cpp](gui.cpp) | [BS-49](https://student-team-kf5ulsrq.atlassian.net/browse/BS-49), [BS-50](https://student-team-kf5ulsrq.atlassian.net/browse/BS-50) | Done |
| [BS-21](https://student-team-kf5ulsrq.atlassian.net/browse/BS-21) | Add component-based application logging | Shayan | [logger.cpp](logger.cpp), [logger.h](logger.h) | [BS-51](https://student-team-kf5ulsrq.atlassian.net/browse/BS-51), [BS-52](https://student-team-kf5ulsrq.atlassian.net/browse/BS-52) | In Progress |
| [BS-22](https://student-team-kf5ulsrq.atlassian.net/browse/BS-22) | Document build, settings, and application usage | Hammad | [README.md](README.md), [docs/](docs/) | [BS-53](https://student-team-kf5ulsrq.atlassian.net/browse/BS-53), [BS-54](https://student-team-kf5ulsrq.atlassian.net/browse/BS-54) | In Progress |

## Development workflow

| Contributor | Branch | Next review |
| --- | --- | --- |
| Hammad | `feature/hammad-documentation` | Reproduce the build and verify the user guide against a clean session. |
| Shayan | `feature/shayan-logging` | Check timestamp precision, INFO filtering and console versus file output. |

1. Start from the latest `main` and work on your assigned branch.
2. Commit your own changes with the Jira key and a description of what changed. Examples include `BS-53: Document the Windows build preset` and `BS-52: Test file logging with console output disabled`.
3. Open a pull request targeting `main`. Include the Jira link, steps to reproduce and observed results.
4. Ask the other teammate to review and run the checks before merging. Update Jira when the acceptance criteria are met.

## Documentation

[Build instructions](docs/BUILD.md) · [User guide](docs/USER_GUIDE.md) · [Project overview](docs/PROJECT_OVERVIEW.md) · [Mining settings](docs/SETTINGS_IMPLEMENTATION.md) · [Logging](docs/LOGGING_README.md)

## License

[MIT License](LICENSE) · Copyright © 2026 Muhammad Hammad Ateeq and Muhammad Shayan Chaudhary
