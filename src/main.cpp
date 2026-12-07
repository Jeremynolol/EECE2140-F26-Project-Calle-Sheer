#include "BudgetAnalyzer.h"
#include "Collection.h"
#include "SetTracker.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <cmath>

namespace {
bool readInteger(const std::string& prompt, int& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a whole number.\n";
    }
}

bool readPrice(const std::string& prompt, double& value) {
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0.0 && std::isfinite(value)) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return true;
        }
        if (std::cin.eof()) return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a finite, nonnegative amount.\n";
    }
}

void printMenu() {
    std::cout << "\nPokémon Card Collection Analyzer\n"
              << "1. Load collection file\n"
              << "2. Show total market value\n"
              << "3. Show spending and profit/loss\n"
              << "4. Compare singles and sealed products\n"
              << "5. Check set completion\n"
              << "6. Check purchases against a budget\n"
              << "7. Write report file\n"
              << "0. Exit\n";
}
}

int main() {
    pokemon::Collection collection;
    bool loaded = false;
    bool running = true;
    while (running) {
        printMenu();
        int choice = -1;
        if (!readInteger("Choose an option: ", choice)) break;
        if (choice == 0) {
            running = false;
        } else if (choice == 1) {
            std::string filename;
            std::cout << "Collection file [data/pokemon_collection.txt]: ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "data/pokemon_collection.txt";
            if (collection.loadFromFile(filename)) {
                loaded = true;
                std::cout << "Loaded " << collection.size() << " records.\n";
            }
        } else if (choice >= 2 && choice <= 5 && !loaded) {
            std::cout << "Load the collection file first.\n";
        } else if (choice == 2) {
            std::cout << std::fixed << std::setprecision(2)
                      << "Total market value: $" << collection.totalMarketValue() << '\n';
        } else if (choice == 3) {
            std::cout << std::fixed << std::setprecision(2)
                      << "Total spent: $" << collection.totalSpent() << '\n'
                      << "Profit/loss: $" << collection.profit() << '\n'
                      << "Return: " << collection.returnPercent() << "%\n";
        } else if (choice == 4) {
            std::cout << std::fixed << std::setprecision(2)
                      << "Individual cards: $" << collection.singleValue() << '\n'
                      << "Sealed products: $" << collection.sealedValue() << '\n';
        } else if (choice == 5) {
            std::string setName;
            int total = 0;
            std::cout << "Set name (match the file): ";
            std::getline(std::cin, setName);
            if (!readInteger("Total cards in this set: ", total)) break;
            if (total <= 0) {
                std::cout << "Set size must be greater than zero.\n";
            } else {
                pokemon::SetTracker tracker(setName, total);
                collection.addCardsToSetTracker(tracker, setName);
                std::size_t missingCount = 0;
                int* missing = tracker.missingCards(missingCount);
                std::cout << tracker.ownedCount() << " of " << tracker.totalCards()
                          << " cards collected (" << std::fixed << std::setprecision(1)
                          << tracker.completionPercent() << "%).\nMissing card numbers: ";
                if (missingCount == 0) std::cout << "none";
                for (std::size_t i = 0; i < missingCount; ++i)
                    std::cout << missing[i] << (i + 1 < missingCount ? ", " : "");
                std::cout << '\n';
                delete[] missing;
            }
        } else if (choice == 6) {
            double budget = 0.0;
            if (!readPrice("Your budget: $", budget)) break;
            pokemon::BudgetAnalyzer analyzer(budget);
            int count = 0;
            if (!readInteger("How many purchase options? ", count)) break;
            if (count < 0) {
                std::cout << "Number of options cannot be negative.\n";
            } else {
                bool inputOk = true;
                for (int i = 0; i < count && inputOk; ++i) {
                    std::string name;
                    double price = 0.0;
                    std::cout << "Option " << (i + 1) << " name: ";
                    std::getline(std::cin, name);
                    if (!readPrice("Price: $", price)) { inputOk = false; break; }
                    analyzer.addOption(name, price);
                }
                if (inputOk) {
                    const std::vector<pokemon::PurchaseOption> affordable = analyzer.affordableOptions();
                    if (affordable.empty()) std::cout << "No options fit this budget.\n";
                    else {
                        std::cout << "Affordable options:\n";
                        for (std::size_t i = 0; i < affordable.size(); ++i)
                            std::cout << "- " << affordable[i].name << ": $"
                                      << std::fixed << std::setprecision(2) << affordable[i].price << '\n';
                        std::cout << "Cheapest affordable price: $" << analyzer.cheapestOption() << '\n';
                    }
                }
            }
        } else if (choice == 7 && !loaded) {
            std::cout << "Load the collection file first.\n";
        } else if (choice == 7) {
            std::string filename;
            std::cout << "Report filename [collection_report.txt]: ";
            std::getline(std::cin, filename);
            if (filename.empty()) filename = "collection_report.txt";
            if (collection.writeReport(filename)) std::cout << "Report written to " << filename << ".\n";
            else std::cout << "Could not write the report file.\n";
        } else {
            std::cout << "Please choose a number from 0 to 7.\n";
        }
    }
    std::cout << "Goodbye.\n";
    return 0;
}
