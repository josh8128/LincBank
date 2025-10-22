#ifndef SAVINGS_H
#define SAVINGS_H

#include "Account.h"
#include "InterestEarning.h"

// Savings class is a child class of account, it can earn interest
// Inherits from account and InterestEarning
class Savings : public Account, public InterestEarning {
private:
    double interestRate; // Interest rate applied to the account balance when using project
    bool isa; // Boolean which indicates if the savings account is an ISA or not

public:
    /// <summary>
    /// Constructor for savings class
    /// Initialises account with initial balance, interest rate and whether its an ISA or not
    /// </summary>
    /// <param name="initialBalance"> Inital balance of the account </param>
    /// <param name="rate"> Account's interest rate </param>
    /// <param name="isIsa"> Type of account, regular savings or ISA </param>
    Savings(double initialBalance, double rate, bool isIsa);
    
    /// <summary>
    /// Deposit/withdraw methods for current account
    /// </summary>
    /// <param name="amount"> Amount to deposit/withdraw into account </param>
    /// <param name="accountIndex"> The index of the accounts to be deposited into /withdrawn from </param>
    /// <param name="isTransfer"> Boolean to indicate whether transaction is a transfer </param>
    void deposit(double amount, int accountIndex, bool isTransfer = false) override;
    void withdraw(double amount, int accountIndex, bool isTransfer = false) override;
    
    /// <summary>
    /// Calculates interest for the specified number of years
    /// </summary>
    /// <param name="years"> Number of years to calculate interest for </param>
    /// <returns> Calculated interest </returns>
    double computeInterest(double years) const override;
    std::string getType() const override;
};

#endif
