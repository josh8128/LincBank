#include "Savings.h"
#include <iostream>
#include <cmath>

/// <summary>
/// Constructor for savings class
/// Initialises savings account with initial balance, interest rate, whether its an ISA or not
/// </summary>
/// <param name="initialBalance"> The initial balance for the savings account </param>
/// <param name="rate"> The account's interest rate </param>
/// <param name="isIsa"> Boolean to indicate if the account is an ISA or regular savings account </param>
Savings::Savings(double initialBalance, double rate, bool isIsa)
    : Account(initialBalance), interestRate(rate), isa(isIsa) {
    addTransaction("initial deposit", initialBalance);
}

/// <summary>
/// Deposits the inputted amount into the account
/// If it's part of a transfer, the message is changed to say where the deposit is coming from
/// </summary>
/// <param name="amount"> Amount to be deposited into account </param>
/// <param name="accountIndex"> Index of the account the transfer originates from (transfer only) </param>
/// <param name="isTransfer"> Boolean to indicate if the deposit is part of a transfer </param>
void Savings::deposit(double amount, int accountIndex, bool isTransfer) {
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
/// Makes sure withdrawal amount doesn't exceed available funds
/// If it is part of a transfer, the message is changed to say where the money is being taken to
/// </summary>
/// <param name="amount"> Amount to be withdrawn from account </param>
/// <param name="accountIndex"> Index of the account the transfer is going to (transfer only) </param>
/// <param name="isTransfer"> Boolean to indicate if the withdrawal is part of a transfer </param>
void Savings::withdraw(double amount, int accountIndex, bool isTransfer) {
    if (amount <= 0) {
        std::cout << "Cannot withdraw negative or zero amount.\n";
    }
    else {
        if (balance - amount < 0) {
            std::cout << "Insufficient funds.\n";
        }
        else {
            balance -= amount;
            addTransaction(isTransfer ? "transfer to account " + std::to_string(accountIndex) : "withdrawal", -amount);
        }
    }
}

double Savings::computeInterest(double years) const {
    const int n = 12;
    return balance * pow(1 + interestRate / n, n * years); // Formula for calculating interest
}

std::string Savings::getType() const {
    return isa ? "ISA" : "Savings account";
}
