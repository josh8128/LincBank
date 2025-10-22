#include "Current.h"
#include <iostream>

/// <summary>
/// Constructor for current account class
/// Initialsies current account with initial balance
/// </summary>
/// <param name="initialBalance"> Initial balance for current account </param>
Current::Current(double initialBalance) : Account(initialBalance) {
    addTransaction("initial deposit", initialBalance);
}

/// <summary>
/// Deposits the inputted amount into the account
/// If it's part of a transfer, the message is changed to say where the deposit is coming from
/// </summary>
/// <param name="amount"> Amount to be deposited into account </param>
/// <param name="accountIndex"> Index of the account the transfer originates from (transfer only) </param>
/// <param name="isTransfer"> Boolean to indicate if the deposit is part of a transfer </param>
void Current::deposit(double amount, int accountIndex, bool isTransfer) {
    if (amount <= 0) {
        std::cout << "Cannot deposit negative or zero amount.\n";
    }
    else {
        balance += amount;
        addTransaction(isTransfer ? "transfer from account " + std::to_string(accountIndex) : "deposit", amount);
    }
    
}

/// <summary>
/// Withdraws inputted amount from the account
/// Makes sure withdrawal amount doesn't exceed overdraft
/// If it is part of a transfer, the message is changed to say where the money is being taken to
/// </summary>
/// <param name="amount"> Amount to be withdrawn from account </param>
/// <param name="accountIndex"> Index of the account the transfer is going to (transfer only) </param>
/// <param name="isTransfer"> Boolean to indicate if the withdrawal is part of a transfer </param>
void Current::withdraw(double amount, int accountIndex, bool isTransfer) {
    if (amount <= 0) {
        std::cout << "Cannot withdraw negative or zero amount.\n";
    }
    else {
        if (balance - amount < -overdraft) {
            std::cout << "Withdrawal exceeds overdraft limit.\n";
        }
        else {
            balance -= amount;
            addTransaction(isTransfer ? "transfer to account " + std::to_string(accountIndex) : "withdrawal", -amount);
        }
    }
}

std::string Current::getType() const {
    return "Current account";
}
