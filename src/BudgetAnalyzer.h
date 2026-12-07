/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        BudgetAnalyzer.h
 * Description: Compares possible collectible purchases with a set budget.
 */

#ifndef BUDGET_ANALYZER_H
#define BUDGET_ANALYZER_H

#include <string>
#include <vector>

namespace pokemon {

struct PurchaseOption {
    std::string name;
    double price;
};

class BudgetAnalyzer {
public:
    // Creates an analyzer with the given spending budget.
    explicit BudgetAnalyzer(double budget);
    // Updates the budget when the supplied amount is nonnegative.
    void setBudget(double budget);
    // Returns the current spending budget.
    double budget() const;
    // Adds a named purchase option when its name and price are valid.
    void addOption(const std::string& name, double price);
    // Returns all purchase options priced within the budget.
    std::vector<PurchaseOption> affordableOptions() const;
    // Returns the lowest affordable price, or -1 if none are affordable.
    double cheapestOption() const;
    // Returns the money left after buying an affordable option, or -1 if over budget.
    double remainingAfter(const PurchaseOption& option) const;

private:
    double budget_;
    std::vector<PurchaseOption> options_;
};

}

#endif