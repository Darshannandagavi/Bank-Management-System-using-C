# Banking Management System Using C Programming

## Overview

The **Banking Management System** is a terminal-based application developed using the **C programming language**.  
It simulates real-world banking operations such as account creation, authentication, balance inquiry, deposit, withdrawal, fund transfer, and administrative control.

The project is designed using a **multi-file modular architecture** and uses **file handling** for persistent data storage.  
All account and transaction data is stored permanently in binary files, ensuring data is retained across multiple executions.

This project demonstrates core programming concepts such as:
- Structures
- File handling
- Modular programming
- Authentication
- Menu-driven applications

---

## Features

### User Features
- Create a new bank account
- Login using account number and password
- Check account balance
- Deposit money
- Withdraw money
- Transfer money between accounts
- View transaction history
- Logout safely

### Admin Features
- Admin login
- View all user accounts
- Search account by account number
- Delete accounts
- Edit account details
- View transaction history of any account

---

## Project Architecture

The project follows a **layered and modular architecture**:

User (Terminal)
↓
Main Menu (main.c)
↓
| Account Module (account.c) |
| Transaction Mod. (transaction.c) |
| Admin Module (admin.c) |
Copy code
  ↓
Persistent Storage (Binary Files)

yaml
Copy code

Each module handles a specific responsibility, ensuring separation of concerns and clean design.

---

## Folder Structure

BankingManagementSystem/
│
├── include/
│ ├── account.h // Account-related declarations
│ ├── transaction.h // Transaction-related declarations
│ └── admin.h // Admin-related declarations
│
├── src/
│ ├── main.c // Entry point and menu handling
│ ├── account.c // Account creation, login, update
│ ├── transaction.c // Deposit, withdraw, transfer, history
│ └── admin.c // Admin operations
│
├── data/
│ ├── accounts.dat // Stores account records (binary)
│ └── transactions.dat // Stores transaction records (binary)
│
├── banking.exe // Compiled executable (Windows)
└── README.md

yaml
Copy code

---

## Data Storage

The system uses **binary file-based storage**:

- `accounts.dat`  
  Stores all account information such as account number, name, password (hashed), and balance.

- `transactions.dat`  
  Stores transaction records including deposits, withdrawals, and transfers.

This approach ensures:
- Permanent storage
- Fast read/write operations
- No dependency on external databases

---

## Compilation Instructions (Windows – MinGW)

### Prerequisites
- Windows OS
- MinGW GCC Compiler installed
- Terminal (PowerShell / CMD)

### Compile the Project

Make sure **banking.exe is not running**, then execute:

```bash
gcc -Iinclude src/main.c src/account.c src/admin.c src/transaction.c -o banking.exe
If compilation is successful, banking.exe will be generated.

Execution Instructions
Run the Application
bash
Copy code
./banking.exe
Important Note (Windows Users)
Do NOT try to recompile while banking.exe is running.
Exit the program completely before recompiling.

Program Execution Flow
Program starts and displays the Main Menu

User chooses one of the following:

Create Account

Login

Admin Login

Exit

After successful login:

User menu is displayed

Banking operations can be performed

Transactions update account balances and are recorded in files

Admin can manage accounts and view system-wide data

User exits → program terminates safely

Security Considerations
Passwords are not stored in plain text

Authentication is required for all sensitive operations

Admin access is restricted

File-based storage prevents accidental data loss

Future Enhancements
Graphical User Interface (GUI)

Database integration (MySQL / SQLite)

Stronger encryption algorithms

Interest calculation

Loan and credit modules

Network-based multi-user access

Conclusion
This Banking Management System demonstrates how a structured, secure, and realistic banking application can be implemented using pure C programming.
It is suitable for academic evaluation and serves as a strong foundation for extending into advanced systems.

Author / Team
Developed as an academic project by a team of students to demonstrate core C programming and software design principles.

References
E. Balagurusamy – Programming in ANSI C

Kernighan & Ritchie – The C Programming Language

GCC Documentation

C File Handling – TutorialsPoint, GeeksforGeeks
