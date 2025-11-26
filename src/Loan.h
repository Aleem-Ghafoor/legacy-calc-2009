#ifndef LOAN_H
#define LOAN_H

#include <stdexcept>
#include <cmath>
#include <sstream>

class Loan {
private:
    long double amount;
    long double annualInterest;
    long int years;

public:
    Loan();
    void setAmount(long double a);
    void setInterest(long double r);
    void setYears(long int y);
    void setPayment(long double pay);
    
    long double getAmount() const;
    long double getInterest() const;
    long int getYears() const;
    
    long double calculateMonthlyPayment() const;
    long double calculateTotalInterest() const;
    long double calculateTotalPayment() const;
    bool isLoanAffordable(long double monthlyIncome) const;
    std::string toString() const;
};

#endif