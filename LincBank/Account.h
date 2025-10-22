#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <vector>
#include <string>
#include "Transaction.h"

// Abstract base class
class Account {
protected:
    double balance; // Account's balance
    std::vector<Transaction> history; // Account's transaction history

public:
    Account(double initialBalance);
    virtual ~Account() {}

    /// <summary>
    /// Pure virtual functions, one to deposit and one to withdraw
    /// Implemented by child classes
    /// </summary>
    /// <param name="amount"> Amount to deposit/withdraw </param>
    /// <param name="AccountIndex"> The index of the account </param>
    /// <param name="isTransfer"> Flag to indicate whether transaction is a transfer or not </param>
    virtual void deposit(double amount, int AccountIndex, bool isTransfer = false) = 0;
    virtual void withdraw(double amount, int AccountIndex, bool isTransfer = false) = 0;
    virtual std::string getType() const = 0;

    double getBalance() const;
    void addTransaction(const std::string& description, double value);
    void viewTransactions() const;
    void viewAccountDetails() const;
    void searchTransactions(double value) const;
};

#endif
