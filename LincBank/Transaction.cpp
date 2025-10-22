#include "Transaction.h"
#define _CRT_SECURE_NO_WARNINGS
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cmath>

/// <summary>
/// Constructs transacton object, with description and value
/// Captures current timestamp
/// </summary>
/// <param name="desc"> Description of transaction </param>
/// <param name="amt"> Value of transaction </param>
Transaction::Transaction(const std::string& desc, double amt) : description(desc), value(amt) {
    // Gets current time as time_t object
    time_t now = time(0);
    // Initialise tm structure to hold the time components
    struct tm tstruct;
    // Buffer to store formatted time string
    char timeBuffer[80];
    // Convert time_t to local time
    tstruct = *localtime(&now);
    // Format time as a string for being displayed
    strftime(timeBuffer, sizeof(timeBuffer), "%a %b %d %X %Y", &tstruct);
    // Store formatted timestamp 
    timestamp = std::string(timeBuffer);
}

const char gbp = 156; // Unicode for £ symbol

/// <summary>
/// Converts transaction details into a string
/// </summary>
/// <returns> Formatted string containing transaction details </returns>
std::string Transaction::toString() const {
    std::ostringstream ss;
    ss << description << ": " << gbp << std::fixed << std::setprecision(2) << value
        << " on " << timestamp;
    return ss.str();
}

/// <summary>
/// Overloads == operator to compare transaction's value with given double
/// Allows direct comparison of a transaction object with numeric value
/// </summary>
/// <param name="value"> The double value to compare against </param>
/// <returns> Returns true if transaction's value is equal to provided value </returns>
bool Transaction::operator==(double value) const {
    return std::fabs(this->value - value) < 1e-6;
}

/// <summary>
/// Overload output stream operator to print transaction's details
/// </summary>
/// <param name="os"> Output stream to write to </param>
/// <param name="t"> Transaction object to output </param>
/// <returns> Reference to the OS for chaining </returns>
std::ostream& operator<<(std::ostream& os, const Transaction& t) {
    os << t.toString();
    return os;
}
