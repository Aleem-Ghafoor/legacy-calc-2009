#include "Loan.h"
#include <cmath>
#include <sstream>

Loan::Loan() : amount(0), annualInterest(0), years(0) {}

void Loan::setAmount(long double a) {
    if (a < 0) throw std::invalid_argument("Negative amount");
    if (a > 1e15) throw std::invalid_argument("Amount too large");
    amount = a;
}

void Loan::setInterest(long double r) {
    if (r < 0) throw std::invalid_argument("Negative interest");
    if (r > 1000) throw std::invalid_argument("Interest rate too high");
    annualInterest = r;
}

void Loan::setYears(long int y) {
    if (y < 0) throw std::invalid_argument("Negative years");
    if (y > 50) throw std::invalid_argument("Loan term too long");
    years = y;
}

void Loan::setPayment(long double pay) {
    if (pay < 0) throw std::invalid_argument("Negative payment");
}

long double Loan::calculateMonthlyPayment() const {
    if (amount == 0 || years == 0) return 0;
    
    long double r = annualInterest / 1200.0;
    long int n = years * 12;

    if (r == 0) {
        return amount / n;
    }
    
    long double power_term = std::exp(n * std::log(1 + r));
    
    if (std::isinf(power_term)) {
        throw std::overflow_error("Calculation overflow");
    }
    
    long double numerator = amount * r * power_term;
    long double denominator = power_term - 1;
    
    if (denominator == 0) {
        throw std::domain_error("Division by zero");
    }
    
    return numerator / denominator;
}

long double Loan::calculateTotalInterest() const {
    long double monthlyPayment = calculateMonthlyPayment();
    return (monthlyPayment * years * 12) - amount;
}

long double Loan::calculateTotalPayment() const {
    return calculateMonthlyPayment() * years * 12;
}

bool Loan::isLoanAffordable(long double monthlyIncome) const {
    if (monthlyIncome <= 0) return false;
    long double emi = calculateMonthlyPayment();
    return emi <= (monthlyIncome * 0.6);
}