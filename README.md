# Zero-Budget-CPP-Project


## Zero-Based Funds Command Line App

A simplified command-line Zero-Based budgeting application built in C++ that helps allocate income across a user's daily needs, giving every dollar a role, with a goal of ending with $0.00!



## Features

This Zero-Based Budgeting Application can...

* Allocate income across **Essentials**, **Wants**, and **Savings** with personalized naming across categories
* An itemized breakdown of your budget as you allocate funds
* Save current budget to a local file (`budget_data.txt`) and can be safely loaded in a future session. 
* Live currency conversion for current exchange rates via the **Frankfurter API**



## Installation & Compilation Requirements

### Requirements
* A C++17 (or newer) compatible compiler (`g++`, or MSVC)
* Header-only third-party libraries (included in the project directory): [`cpp-httplib`](https://github.com) (`httplib.h`), [`nlohmann/json`](https://github.com) (`json.hpp`)
* **OpenSSL** (`libssl` and `libcrypto`) for HTTPS support in `cpp-httplib`


### Build & Run

#### Option 1: Windows (MSVC Developer Command Prompt)
```bash
cl /EHsc /std:c++17 /I "C:\Program Files\OpenSSL-Win64\include" main.cpp Transaction.cpp Category.cpp /Fe:ZeroBudgetApp.exe /link /LIBPATH:"C:\Program Files\OpenSSL-Win64\lib\VC\x64\MD"
ZeroBudgetApp.exe
```
*(Update the OpenSSL include and library paths above if OpenSSL is installed in a different directory on your machine.)*

#### Option 2: Linux / macOS (`g++`)
```bash
g++ -std=c++17 main.cpp Category.cpp Transaction.cpp -lssl -lcrypto -lpthread -o ZeroBudgetApp
./ZeroBudgetApp
```



## Architecture Overview

* **Transaction.h, Transaction.cpp:** Encapsulates a single budget line that stores the user's descriptor (`item`) and desired value (`amount`).

* **Category.h, Category.cpp:** Represents a budget bucket for the allocated categories (*Essentials*, *Wants*, and *Savings*) stored in a dynamic `std::vector<Transaction>`, tracks its own subtotal and displays an itemized budget breakdown.

* **main.cpp:** Directs the main CLI loop, enforces input validation, handles exception-safe file persistence, manages categories via `std::map`, and fetches live exchange data.