#ifndef CURRENT_H
#define CURRENT_H

#include "Account.h"

// Current class is a child class of Account class
class Current : public Account {
private:
    const double overdraft = 500; // Sets overdraft limit for current account

public:
    // Constructor for current class
    Current(double initialBalance);
    
    /// <summary>
    /// Deposit/withdraw methods for current account
    /// </summary>
    /// <param name="amount"> Amount to deposit/withdraw into account </param>
    /// <param name="accountIndex"> The index of the accounts to be deposited into /withdrawn from </param>
    /// <param name="isTransfer"> Boolean to indicate whether transaction is a transfer </param>
    void deposit(double amount, int accountIndex, bool isTransfer = false) override;
    void withdraw(double amount, int accountIndex, bool isTransfer = false) override;
    std::string getType() const override;
};

#endif
