
# Bank Management System

![C++20](https://img.shields.io/badge/C%2B%2B-20-blue)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![IDE](https://img.shields.io/badge/IDE-Visual%20Studio-purple)

A console-based Bank Management System developed in C++ using Object-Oriented Programming (OOP). The project provides banking operations, client and user management, transaction tracking, permission-based access control, and currency exchange.


## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [OOP Concepts](#oop-concepts)
- [Project Structure](#project-structure)
- [Technologies Used](#technologies-used)
- [Requirements](#requirements)
- [How to Run](#how-to-run)
- [Default Login Credentials](#default-login-credentials)
- [Permissions](#permissions)
- [Data Storage](#data-storage)
- [Documentation (UML)](#documentation-uml)
- [Known Limitations](#known-limitations)
- [Learning Outcomes](#learning-outcomes)
- [Author](#author)

## Overview

The Bank Management System simulates essential banking operations through an interactive console interface.

It allows users to manage bank clients, perform financial transactions, control user access permissions, review transfer and login records, and convert between currencies.

The project focuses on applying OOP principles to build a modular application, with responsibilities separated across different classes and header files.


## Features

### 1. Client Management
- Display all registered clients.
- Add new clients.
- Update client information.
- Delete existing clients.
- Search for clients using their account numbers.

### 2. Banking Transactions
- **Deposit:** Add money to a client's account.
- **Withdraw:** Withdraw money while checking the available balance.
- **Transfer:** Transfer money between client accounts.
- **Total Balances:** Display the total balance of all clients.
- **Transfer Log:** View transfer records, including date, source and destination accounts, amount, balances after the transfer, and the user who performed it.

### 3. User Management
- Display all registered users.
- Add new users.
- Update user information.
- Delete users.
- Search for users.
- Assign access permissions to users.

### 4. Authentication & Access Control
- User login and logout (locked after 3 failed attempts).
- Login register to track login activity.
- Permission-based access control using bitwise flags.
- Passwords are stored in encoded form (see [Known Limitations](#known-limitations)).

### 5. Currency Exchange
- Display the available currencies.
- Search for currencies by country or currency code.
- Update currency exchange rates.
- Convert amounts between currencies using the stored rates (USD is used as the base).

## OOP Concepts

- **Classes & Objects:** The application is divided into classes, each responsible for specific functionality.
- **Encapsulation:** Data members are private and accessed through getters/setters and properties.
- **Inheritance:** `clsBankClient` and `clsUser` inherit from `clsPerson`; all screens inherit from `clsScreen`.
- **Abstraction:** Screens call methods like `Find()` and `Save()` without knowing how data is stored in files.
- **Constructors:** Initialize objects (including calling the base class constructor).
- **Method Overloading:** `Find()` has two versions (by account number, or by account number and PIN).
- **Static Members & Methods:** Used for finders, list loaders, utilities, and all screen methods.
- **Object Modes:** Each object tracks its state (`EmptyMode`, `UpdateMode`, `AddNewMode`), so one `Save()` method handles both adding and updating.
- **Access Specifiers:** `private`, `protected`, and `public` control visibility.


## Project Structure

```
Bank-Management-System/
├── README.md
├── .gitignore
├── docs/
│   └── Bank_Management_System_UML.md      # UML class diagrams
└── Bank Project OOP/
    ├── Bank Project OOP.cpp               # Entry point (main)
    ├── Bank Project OOP.vcxproj           # Visual Studio project
    ├── *.h                                # Classes (one header per class)
    └── *.txt                              # Data files
```

| File / Class | Responsibility |
|---|---|
| `clsPerson` | Base class for personal information |
| `clsBankClient` | Client data and banking operations |
| `clsUser` | User data, authentication, and permissions |
| `clsCurrency` | Currency information and conversion |
| `clsScreen` | Base class for screens: header drawing and access checks |
| `clsMainScreen` | Main application menu |
| `clsTransactionsScreen` | Transactions menu |
| `clsManageUsersScreen` | User management menu |
| `clsCurrencyExchangeMainScreen` | Currency exchange menu |
| `clsDate` | Date-related operations |
| `clsString` | String manipulation utilities |
| `clsInputValidate` | Input validation |
| `clsUtil` | General utility functions |
| `Global.h` | Holds `CurrentUser`, the logged-in user |

The project also contains separate screen classes for individual operations (adding, updating, deleting, finding, and listing clients, users, and currencies).

## Technologies Used

- **Language:** C++20
- **Paradigm:** Object-Oriented Programming
- **File Handling:** C++ file streams (`fstream`)
- **Data Structures:** `vector`, `string`
- **IDE:** Microsoft Visual Studio

## Requirements

- **Windows** (the code uses Windows console commands such as `system("cls")`).
- **Microsoft Visual Studio** with the *Desktop development with C++* workload.
- The project uses the MSVC `__declspec(property)` extension, so it must be compiled with **MSVC**. GCC and Clang are not supported.


## How to Run

### Using Visual Studio
1. Clone the repository:
   ```bash
   git clone https://github.com/TasbihMohammed/Bank-Management-System.git
   ```
2. Open `Bank Project OOP/Bank Project OOP.vcxproj` in Visual Studio.
3. If Visual Studio reports an unavailable toolset, right-click the project, choose **Retarget Projects**, and select the toolset installed on your machine. The project is set to `v145` (Visual Studio 2026); for Visual Studio 2022 use `v143`.
4. Build and run with **F5**.

### Using the command line (MSVC)
Open the **Developer Command Prompt for Visual Studio**, then:
```bat
cd "Bank Project OOP"
cl /std:c++20 /EHsc "Bank Project OOP.cpp" /Fe:BankSystem.exe
BankSystem.exe
```

> **Important:** Run the program from inside the `Bank Project OOP` folder (or press F5 in Visual Studio). The `.txt` data files are opened by relative name, so they must be in the working directory.


## Default Login Credentials

The repository includes sample data so you can log in right away:

| Username | Password | Access |
|---|---|---|
| `User1` | `1234` | Full access (admin) |
| `User2` | `2222` | List clients and add new clients only |

Sample client accounts: `A101` (PIN `1111`) and `A102` (PIN `2222`).



## Permissions

Permissions are stored as a single number built from bit flags, so a user can have any combination:

| Permission | Value |
|---|---|
| Show clients list | 1 |
| Add new client | 2 |
| Delete client | 4 |
| Update client | 8 |
| Find client | 16 |
| Transactions | 32 |
| Manage users | 64 |
| Show login register | 128 |
| Full access | -1 |

Example: a user with `1 + 4 = 5` can list and delete clients only.

## Data Storage

The application stores data in text files, one record per line, with fields separated by `#//#`:

- `Clients.txt` – client records.
- `Users.txt` – user records.
- `Currencies.txt` – currencies and exchange rates.
- `TransferLog.txt` – transfer records.
- `LoginRegester.txt` – login activity records.

Example client record (name, email, phone, account number, PIN, balance):
```
Dina#//#Waleed#//#dina_w@gmail.com#//#010156199#//#A101#//#1111#//#200.000000
```

## Documentation (UML)

UML class diagrams (model classes, screen inheritance, and screen navigation) are available in
[`docs/Bank_Management_System_UML.md`](docs/Bank_Management_System_UML.md).

## Known Limitations

- Windows only, and MSVC only (see [Requirements](#requirements)).
- User passwords are only encoded with a simple character shift, which is **not real encryption**. Client PINs are stored as plain text.
- File-based storage: every update reloads and rewrites the whole file, and there is no support for multiple users at the same time.
- `Transfer` has no rollback if it fails between the withdrawal and the deposit.

### Possible improvements
- Replace the character shift with proper password hashing.
- Move the storage to a database (e.g. SQLite).
- Make the code portable (remove `__declspec(property)` and Windows-only commands).


## Learning Outcomes

Through this project, I practiced applying OOP principles in a larger C++ application, organizing code into reusable classes, working with file handling, implementing authentication and access control, and managing data across interconnected components.

## Author

**Tasbih Mohammed** – [GitHub](https://github.com/TasbihMohammed)
