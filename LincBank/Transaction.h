#ifndef TRANSACTION_H
#define TRANSACTION_H

#define _CRT_SECURE_NO_WARNINGS
#include <string>
#include <iostream>

// Represents a single transaction
// Stores transaction details: description, value, timestamp
class Transaction {
public:
    std::string description; // Description of transaction, deposit/withdrawal
    double value; // The value of the transaction
    std::string timestamp; // The timestamp of when the transaction occured

    /// <summary>
    /// Constructs the transaction object with a description and value
    /// </summary>
    /// <param name="desc"> The description of the transaction </param>
    /// <param name="amt"> The value of the transaction </param>
    Transaction(const std::string& desc, double amt);
    std::string toString() const;
    /// <summary>
    /// Overloads == operator to compare transaction's value with given double
    /// Allows direct comparison of a transaction object with numeric value
    /// </summary>
    /// <param name="value"> The double value to compare against </param>
    /// <returns> Returns true if transaction's value is equal to provided value </returns>
    bool operator==(double value) const;
    /// <summary>
    /// Overload output stream operator to print transaction's details
    /// </summary>
    /// <param name="os"> Output stream to write to </param>
    /// <param name="t"> Transaction object to output </param>
    /// <returns> Reference to the OS for chaining </returns>
    friend std::ostream& operator<<(std::ostream& os, const Transaction& t);
};

#endif
