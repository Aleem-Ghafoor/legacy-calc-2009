#include <iostream>
#include <iomanip>
#include "Loan.h"
#include "Utils.h"

/**
 * @brief Display loan calculation results in formatted way
 */
void displayLoanDetails(const Loan& loan) {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n📊 LOAN CALCULATION RESULTS" << std::endl;
    std::cout << "=================================" << std::endl;
    std::cout << "Principal Amount:   ₹" << std::setw(12) << loan.getAmount() << std::endl;
    std::cout << "Annual Interest:    " << std::setw(12) << loan.getInterest() << "%" << std::endl;
    std::cout << "Loan Term:          " << std::setw(12) << loan.getYears() << " years" << std::endl;
    std::cout << "=================================" << std::endl;
    
    double emi = loan.calculateMonthlyPayment();
    double totalInterest = loan.calculateTotalInterest();
    double totalPayment = loan.calculateTotalPayment();
    
    std::cout << "Monthly EMI:        ₹" << std::setw(12) << emi << std::endl;
    std::cout << "Total Interest:     ₹" << std::setw(12) << totalInterest << std::endl;
    std::cout << "Total Payment:      ₹" << std::setw(12) << totalPayment << std::endl;
    std::cout << "=================================" << std::endl;
    
    // Additional insights
    double interestPercentage = (totalInterest / loan.getAmount()) * 100;
    std::cout << "Interest/Principal: " << std::setw(12) << interestPercentage << "%" << std::endl;
}

int main(int argc, char** argv) {
    std::cout << "🏠 LOAN EMI CALCULATOR" << std::endl;
    std::cout << "======================" << std::endl;
    
    try {
        Loan loan;
        auto config = loadConfig("config.txt");
        
        // Set loan parameters (use config or defaults)
        double amount = 100000;
        double interest = 7.5;
        int years = 5;
        
        if(config.count("DEFAULT_AMOUNT")) amount = config["DEFAULT_AMOUNT"];
        if(config.count("DEFAULT_INTEREST")) interest = config["DEFAULT_INTEREST"];
        if(config.count("DEFAULT_PERIOD")) years = static_cast<int>(config["DEFAULT_PERIOD"]);
        
        loan.setAmount(amount);
        loan.setInterest(interest);
        loan.setYears(years);
        
        // Display results
        displayLoanDetails(loan);
        
        // Affordability check
        double monthlyIncome = 50000;
        if(loan.isLoanAffordable(monthlyIncome)) {
            std::cout << "\n✅ Loan is affordable with monthly income of " << monthlyIncome << std::endl;
        } else {
            std::cout << "\n⚠️  Loan may not be affordable with monthly income of " << monthlyIncome << std::endl;
        }
        
    } catch(const std::exception& e) {
        std::cerr << "\n❌ ERROR: " << e.what() << std::endl;
        return 1;
    }
    
    std::cout << "\n🎉 Calculation completed successfully!" << std::endl;
    return 0;
}