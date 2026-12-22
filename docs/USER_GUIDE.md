# Using AlgoChain

[Build the clients](BUILD.md) and launch one. Each process creates a separate local ledger. Closing the program discards the ledger and pending transactions.

## Transfer exercise

Start a fresh console. Enter each response separately. Use the exact spelling shown for addresses.

1. Choose **8**. Expect one genesis block, difficulty 1, reward 10 and an empty pool.
2. Choose **1**, then enter `Zain`, `Ali` and `50`. Choose **5** to inspect the pool. Choose **6** and enter `Zain`. His balance is still 1,000.
3. Choose **2** and wait for mining to return. The search may take about ten seconds. Choose **3** to inspect block 1. Its previous hash should match the hash of block 0.
4. Choose **4** for structural validation. Repeat **6** for each account. Check **5** for an empty pool.
5. Choose **7** to undo the mined block. Check the balances and pool again. A second undo should fail because genesis is protected.
6. Choose **9** to exit.

| Stage | Zain | Ali | SYSTEM | MINER | Pending |
| --- | ---: | ---: | ---: | ---: | ---: |
| Before mining | 1,000 | 1,000 | 1,000,000 | 0 | 1 |
| After mining | 950 | 1,050 | 999,990 | 10 | 0 |
| After undo | 1,000 | 1,000 | 1,000,000 | 0 | 1 |

The ordinary transfer and reward settle together. Undo reverses both entries and puts only the ordinary transfer back in the pool.

## Desktop controls

The SFML client starts with two example transfers. Open **Transaction Pool** before adding your own. The screen previews up to eight entries. Use the console in a separate exercise if you need a full printed list.

| Goal | Desktop action |
| --- | --- |
| Submit a payment | Open Add Transaction, select each field, enter addresses and a positive amount, then submit. Verify the pool count. |
| Inspect a block | Select Mine Block, then View Blockchain. Scroll with the mouse wheel. Some details are placeholders. Check the chain-level indicator. |
| Inspect accounts | Open Check Balance and enter an address. Unknown addresses return zero. |
| Change mining | In Settings, apply difficulty 1–6 and a positive reward. Check Statistics. Reset restores 1 and 10 for subsequent attempts. |
| Navigate | Backspace edits the active field. Escape returns from a subview to the menu. Undo is available only in the console. |

## Check unexpected results

- **Payment missing.** Try a fresh console session and submit 1,001 from Zain to Ali. The pool should stay empty. Check the pool rather than relying on a success message. Identical addresses and nonpositive amounts are rejected.
- **Several payments exceed the balance.** Each submission checks the recorded balance independently. The pool reserves no funds.
- **Valid after a timeout.** Structural checks do not enforce the mining target. A timeout can still produce a block.
- **No log file.** See [logging](LOGGING_README.md) for the initialization order.
- **Blank labels.** Launch from the build directory and check for the copied font.

Use simulated amounts only. The program uses local names without authentication and does not communicate with peers.
