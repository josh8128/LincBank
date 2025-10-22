#include "Account.h"
#include <iostream>
#include <iomanip>

/// <summary>
/// Constructor to initialise the account with an initial balance
/// </summary>
/// <param name="initialBalance"> Initial balance for the account </param>
Account::Account(double initialBalance) : balance(initialBalance) {}

const char gbp = 156;

double Account::getBalance() const {
    return balance;
}

// Adds transaction to account history
void Account::addTransaction(const std::string& description, double value) {
    history.emplace_back(description, value);
}

void Account::viewTransactions() const {
    // Loops through each transaction and prints it
    for (const auto& t : history) {
        std::cout << "-- " << t.toString() << "\n";
    }
    std::cout << "\n";
}

// Displays account details, e.g. balance and transaction history
void Account::viewAccountDetails() const {
    std::cout << getType() << " | Balance: " << gbp << std::fixed << std::setprecision(2) << balance << "\n";
    viewTransactions();
}

/// <summary>
/// Search transactions for a specified value, if it is found it will print them
/// </summary>
/// <param name="value"> The value being searched for </param>
void Account::searchTransactions(double value) const {
    bool found = false;
    for (const auto& t : history) {
        if (t == value) {
            std::cout << t.toString() << "\n"; // Print the matching transaction
            found = true; // Set to true if value is found
        }
    }
    if (!found) {
        std::cout << "No transactions found with value " << gbp << value << "\n";
    }
}
