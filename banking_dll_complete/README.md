
# Banking System Using Doubly Linked Lists

## Files
- `banking_system.cpp` — complete C++ program with sections A–G.
- `pseudocode_A_to_G.md` — separate pseudocode for every required part.

## Compile on Windows
Install a C++ compiler such as MinGW-w64 and make sure `g++` is in PATH.

Open CMD in this folder and run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic banking_system.cpp -o banking_system
banking_system.exe
```

## Suggested test
1. Register account 1001, name Alice, password demo1, opening balance 500.00.
2. Register account 1002, name Bob, password demo2, opening balance 100.00.
3. Deposit 25.50 into 1001.
4. Withdraw 10.00 from 1002.
5. Transfer 50.00 from 1001 to 1002.
6. Display both accounts and verify balances.
7. Display transaction history for 1001.
8. Sort accounts and reverse the account DLL.
9. Save, exit, restart, and load records.

## Important educational limitations
- Passwords are stored as plain text in this demonstration. Do not use this for real users. Production systems need a modern password hashing algorithm and secure credential handling.
- Text files are demonstration persistence, not a transactional banking database.
- Transfer validation is completed before changing either in-memory balance, but true atomicity and crash recovery require a database transaction and durable logging.
- This program is a learning project, not production banking software.
- Account and transaction records are stored in DLL nodes. File streams and strings are used for input/output, not as alternative record data structures.
