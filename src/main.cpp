/*
 * Full Name(s): Jeremy Calle, Abdalrhman Sheer
 * Student ID(s): [Jeremy's ID], [Abdalrhman's ID]
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      [Your section]
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         main.cpp
 * Compilation:  g++ -std=c++11 -Wall src/*.cpp -o project
 * Description:  This program analyzes the value, profitability,
 *               and set completion of a Pokemon card collection.
 *               The main function provides a menu that allows
 *               users to access the different functionalities.
 */
// TODO: Include your own class headers here.

// Keep main() short: create the top-level object(s) and hand the work
// to your classes and functions (Handout requirement R7).
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

#include "Collection.h"
#include "SetTracker.h"
#include "BudgetAnalyzer.h"

using namespace std;
using namespace pokemon;

bool readInt(int& value)
{
    string line;
    getline(cin, line);

    istringstream input(line);
    char extra;

    return (input >> value) && !(input >> extra);
}

bool readDouble(double& value)
{
    string line;
    getline(cin, line);

    istringstream input(line);
    char extra;

    return (input >> value) && !(input >> extra);
}

// Displays the completion and missing cards of a set
void showSet(const Collection& collection)
{
    string name;
    int total;

    cout << "Enter set name: ";
    getline(cin, name);

    cout << "Enter total cards in set: ";

    if (!readInt(total) || total <= 0 || name.empty())
    {
        cout << "Invalid set information.\n";
        return;
    }

    SetTracker tracker(name, total);
    collection.addCardsToSetTracker(tracker, name);

    cout << "Owned: " << tracker.ownedCount()
         << "/" << total << endl;

    cout << "Completion: "
         << tracker.completionPercent() << "%\n";

    size_t count;
    int* missing = tracker.missingCards(count);

    cout << "Missing card numbers: ";

    if (count == 0)
        cout << "None";

    for (size_t i = 0; i < count; i++)
        cout << missing[i] << " ";

    cout << endl;

    delete[] missing;
}

// Displays purchase options that are within the user's budget.
void showBudget()
{
    double budget, price;
    int count;
    string name;

    cout << "Enter budget: $";

    if (!readDouble(budget) || budget < 0)
    {
        cout << "Invalid budget.\n";
        return;
    }

    BudgetAnalyzer analyzer(budget);

    cout << "How many purchase options? ";

    if (!readInt(count) || count <= 0)
    {
        cout << "Invalid number of options.\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "Enter item name: ";
        getline(cin, name);

        cout << "Enter price: $";

        if (!readDouble(price) || price < 0 || name.empty())
        {
            cout << "Invalid purchase option.\n";
            return;
        }

        analyzer.addOption(name, price);
    }

    vector<PurchaseOption> options =
        analyzer.affordableOptions();

    if (options.empty())
        cout << "No affordable options.\n";

    for (size_t i = 0; i < options.size(); i++)
    {
        cout << options[i].name
             << " - $" << options[i].price
             << " | Remaining: $"
             << analyzer.remainingAfter(options[i])
             << endl;
    }

    if (!options.empty())
        cout << "Cheapest option: $"
             << analyzer.cheapestOption() << endl;
}

int main()
{
    Collection collection;
    int choice;

    cout << fixed << setprecision(2);

    while (true)
    {
        cout << "\n=== BIG MONEY CARDBOARD ===\n"
             << "1. Load collection\n"
             << "2. Collection value\n"
             << "3. Profit analysis\n"
             << "4. Sealed vs. single cards\n"
             << "5. Set completion\n"
             << "6. Budget analysis\n"
             << "7. Export report\n"
             << "0. Exit\n"
             << "Enter choice: ";

        if (!readInt(choice))
        {
            if (cin.eof())
                break;

            cout << "Invalid choice.\n";
            continue;
        }

        if (choice == 0)
            break;

        if (choice < 1 || choice > 7)
        {
            cout << "Invalid choice.\n";
            continue;
        }

        if (choice == 1)
        {
            if (collection.loadFromFile("data/collection.txt"))
                cout << collection.size()
                     << " records loaded.\n";
        }

        else if (choice == 6)
        {
            showBudget();
        }

        else if (collection.size() == 0)
        {
            cout << "Load a collection first.\n";
        }

        else if (choice == 2)
        {
            cout << "Market value: $"
                 << collection.totalMarketValue() << endl;
        }

        else if (choice == 3)
        {
            cout << "Total spent: $"
                 << collection.totalSpent() << endl;

            cout << "Profit/loss: $"
                 << collection.profit() << endl;

            cout << "Return: "
                 << collection.returnPercent() << "%\n";
        }

        else if (choice == 4)
        {
            cout << "Single cards: $"
                 << collection.singleValue() << endl;

            cout << "Sealed products: $"
                 << collection.sealedValue() << endl;
        }

        else if (choice == 5)
        {
            showSet(collection);
        }

        else if (choice == 7)
        {
            if (collection.writeReport("data/report.txt"))
                cout << "Report saved to data/report.txt\n";
            else
                cout << "Could not write report.\n";
        }
    }

    return 0;
}