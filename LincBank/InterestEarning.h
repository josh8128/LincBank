#ifndef INTEREST_EARNING_H
#define INTEREST_EARNING_H

// Interface to be used by savings class to implement computeInterest method
class InterestEarning {
public:
    /// <summary>
    /// Pure virtual function used to calculate the interest earnt over a specified number of years
    /// </summary>
    /// <param name="years"> The number of years to calculate the interest for </param>
    /// <returns> The calculated interest </returns>
    virtual double computeInterest(double years) const = 0;
};

#endif
