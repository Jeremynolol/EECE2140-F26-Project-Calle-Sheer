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
    explicit BudgetAnalyzer(double budget);
    void setBudget(double budget);
    double budget() const;
    void addOption(const std::string& name, double price);
    std::vector<PurchaseOption> affordableOptions() const;
    double cheapestOption() const;
    double remainingAfter(const PurchaseOption& option) const;

private:
    double budget_;
    std::vector<PurchaseOption> options_;
};

}
#endif
