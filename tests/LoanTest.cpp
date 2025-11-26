#include <iostream>
#include <cmath>
#include <cassert>
#include "Loan.h"  // ✅ YEH LINE CHANGE KARO - "../" HATA DO
// #include "../Loan.h"  // ❌ ISKO REMOVE KARO

void testMonthlyPayment() {
    Loan loan;
    loan.setAmount(10000);
    loan.setInterest(5.0);
    loan.setYears(1);
    
    double emi = loan.calculateMonthlyPayment();
    std::cout << "Monthly Payment: " << emi << std::endl;
    
    if (std::isnan(emi) || std::isinf(emi) || emi <= 0) {
        std::cout << "FAIL: Invalid EMI calculation" << std::endl;
        return;
    }
    
    if (emi > 800 && emi < 900) {
        std::cout << "PASS: EMI calculation is reasonable" << std::endl;
    } else {
        std::cout << "WARNING: EMI value seems unusual" << std::endl;
    }
}

void testInvalidInputs() {
    Loan loan;
    
    try {
        loan.setAmount(-1000);
        std::cout << "FAIL: Should have thrown exception for negative amount" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "PASS: Correctly caught exception for negative amount" << std::endl;
    }
    
    try {
        loan.setInterest(-5.0);
        std::cout << "FAIL: Should have thrown exception for negative interest" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "PASS: Correctly caught exception for negative interest" << std::endl;
    }
}

void testZeroInterest() {
    Loan loan;
    loan.setAmount(12000);
    loan.setInterest(0.0);
    loan.setYears(1);
    
    double emi = loan.calculateMonthlyPayment();
    std::cout << "Zero Interest EMI: " << emi << std::endl;
    
    double expected = 12000.0 / 12;
    if (std::abs(emi - expected) < 0.01) {
        std::cout << "PASS: Zero interest calculation correct" << std::endl;
    } else {
        std::cout << "FAIL: Zero interest calculation incorrect" << std::endl;
    }
}

int main() {
    std::cout << "=== Loan Calculator Tests ===" << std::endl;
    
    testMonthlyPayment();
    testInvalidInputs();
    testZeroInterest();
    
    std::cout << "=== Tests Complete ===" << std::endl;
    return 0;
}