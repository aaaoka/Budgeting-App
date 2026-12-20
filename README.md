# Envelope Budgeting System

## Project Description

The **Envelope Budgeting System** is a C++ command-line application that uses the envelope budgeting method to help users organize their income and track their spending.

Users can divide their income into individual spending categories (envelopes), record purchases against those categories, and monitor how much money they have allocated, spent, and have remaining.

The application also supports saving and loading budget information through an external text file, allowing users to continue working with previously saved budgets.

## Features

- **Budget Creation:** Start a budget by entering a total income amount.
- **Envelope Management:** Create and delete spending envelopes.
- **Income Allocation:** Assign portions of the available income to individual envelopes.
- **Purchase Tracking:** Record purchases with descriptions and amounts.
- **Purchase Management:** View purchase histories and remove recorded purchases.
- **Budget Summaries:** Review total income, allocated funds, spending, and remaining balances.
- **Envelope Details:** View individual envelope balances and transaction histories.
- **Data Persistence:** Save budget information to an external text file and load it during a future session.
- **Input Validation:** Validate user input to help prevent invalid entries and unexpected program behavior.

## Installation and Compilation

### Requirements

- A C++ compiler that supports C++17 or later.
- Microsoft Visual Studio 2022 or another compatible C++ development environment.

### Microsoft Visual Studio

1. Download or extract the project files.
2. Open the project or create a new C++ Console Application in Visual Studio.
3. Add all project `.cpp` and `.h` files to the project.
4. Set the C++ language standard to **C++17** or later.
5. Build the solution.
6. Run the application.

The application creates and uses `budget.txt` in its working directory to store saved budget information.

## Architecture Overview

The application uses object-oriented programming to separate budgeting functionality into individual classes.

### `Budget`

Manages the user's overall budget. It stores the total income and maintains a collection of spending categories. It also handles category management, calculates allocated and remaining income, and provides the functionality to save and load budget data.

### `SpendingCategory`

Represents an individual spending envelope. Each category stores its name, allocated amount, total amount spent, and a collection of transactions. It calculates the remaining balance and manages purchases associated with the category.

### `Transaction`

Represents an individual purchase. Each transaction stores a description and monetary amount.

### `Utility`

Contains reusable utility functions for formatting monetary values, clearing the console display, and handling input stream cleanup.

### `Exec`

Contains the application's main command-line interface and coordinates user interaction with the budgeting classes.

## Standard Template Library (STL)

The application uses C++ Standard Template Library containers to manage dynamically sized collections of data.

- `std::vector<SpendingCategory*>` stores the spending categories managed by the `Budget` class.
- `std::vector<Transaction>` stores the purchases associated with each `SpendingCategory`.

These containers allow the application to manage varying numbers of envelopes and transactions without relying on fixed-size arrays.

## Data Storage

Budget information is stored in an external text file named `budget.txt`.

Saved information includes:
- Total budget income.
- Spending category names.
- Allocated amounts for each category.
- Purchase descriptions and amounts.

The application can load this information when starting a new session, restoring the previously saved budget and its transaction history.

## Project Notes

This project was developed as part of a C++ programming course to demonstrate object-oriented programming, STL container usage, input validation, and file handling.