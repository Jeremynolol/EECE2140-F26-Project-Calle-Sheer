/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        BudgetAnalyzer.cpp
 * Description: Implements validation and budget comparisons for purchase options.
 */

#include "BudgetAnalyzer.h"

namespace pokemon {
BudgetAnalyzer::BudgetAnalyzer(double amount) : budget_(amount >= 0.0 ? amount : 0.0), options_() {}
void BudgetAnalyzer::setBudget(double amount) { if (amount >= 0.0) budget_ = amount; }
double BudgetAnalyzer::budget() const { return budget_; }
void BudgetAnalyzer::addOption(const std::string& name, double price) {
    // Keep empty names and negative prices out of the purchase list.
    if (!name.empty() && price >= 0.0) {
        PurchaseOption option = {name, price};
        options_.push_back(option);
    }
}
std::vector<PurchaseOption> BudgetAnalyzer::affordableOptions() const {
    std::vector<PurchaseOption> result;
    // Show only options the collector can buy with the current budget.
    for (std::size_t i = 0; i < options_.size(); ++i)
        if (options_[i].price <= budget_) result.push_back(options_[i]);
    return result;
}
double BudgetAnalyzer::cheapestOption() const {
    double cheapest = -1.0;
    // -1 indicates that no stored option is affordable.
    for (std::size_t i = 0; i < options_.size(); ++i)
        if (options_[i].price <= budget_ && (cheapest < 0.0 || options_[i].price < cheapest))
            cheapest = options_[i].price;
    return cheapest;
}
double BudgetAnalyzer::remainingAfter(const PurchaseOption& option) const {
    return option.price <= budget_ ? budget_ - option.price : -1.0;
}
}
