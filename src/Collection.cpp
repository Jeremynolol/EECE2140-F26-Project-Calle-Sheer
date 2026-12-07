/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        Collection.cpp
 * Description: Implements collection file loading, calculations, and report writing.
 */

#include "Collection.h"
#include "Collectible.h"
#include "SingleCard.h"
#include "SealedProduct.h"
#include "SetTracker.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace pokemon {
namespace {
bool readPrice(const std::string& text, double& value) {
    std::istringstream input(text);
    input >> value;
    // Accept a price only when the entire field is a valid nonnegative number.
    return input && input.peek() == std::char_traits<char>::eof() &&
           std::isfinite(value) && value >= 0.0;
}
bool readInteger(const std::string& text, int& value) {
    std::istringstream input(text);
    input >> value;
    return input && input.peek() == std::char_traits<char>::eof();
}
}

Collection::Collection() : collectibles_(), cardInfo_() {}
Collection::~Collection() {
    for (std::size_t i = 0; i < collectibles_.size(); ++i) delete collectibles_[i];
}

void Collection::addCollectible(Collectible* item, const std::string& setName, int cardNumber) {
    if (item == 0) return;
    collectibles_.push_back(item);
    CardInfo info = {setName, cardNumber};
    cardInfo_.push_back(info);
}

bool Collection::loadFromFile(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file) {
        std::cerr << "Could not open collection file: " << filename << '\n';
        return false;
    }
    // Stage records first so an invalid file cannot replace the current collection.
    std::vector<Collectible*> loaded;
    std::vector<CardInfo> infoList;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (line.empty() || line[0] == '#') continue;
        std::istringstream row(line);
        std::string type, name, setName, numberText, conditionText;
        std::string quantityText, purchaseText, marketText;
        if (!std::getline(row, type, '|') || !std::getline(row, name, '|') ||
            !std::getline(row, setName, '|') || !std::getline(row, numberText, '|') ||
            !std::getline(row, conditionText, '|') || !std::getline(row, quantityText, '|') ||
            !std::getline(row, purchaseText, '|') || !std::getline(row, marketText) || name.empty()) {
            std::cerr << "Invalid record on line " << lineNumber << '\n';
            for (std::size_t i = 0; i < loaded.size(); ++i) delete loaded[i];
            return false;
        }
        int number = 0, quantity = 0;
        double purchase = 0.0, market = 0.0;
        if (!readInteger(numberText, number) || !readInteger(quantityText, quantity) || quantity <= 0 ||
            !readPrice(purchaseText, purchase) || !readPrice(marketText, market)) {
            std::cerr << "Invalid number or price on line " << lineNumber << '\n';
            for (std::size_t i = 0; i < loaded.size(); ++i) delete loaded[i];
            return false;
        }
        // Build the right derived type; virtual functions handle its valuation.
        Collectible* item = 0;
        if (type == "single") {
            Condition condition;
            if (conditionText == "POOR") condition = POOR;
            else if (conditionText == "PLAYED") condition = PLAYED;
            else if (conditionText == "LIGHTLY_PLAYED") condition = LIGHTLY_PLAYED;
            else if (conditionText == "NEAR_MINT") condition = NEAR_MINT;
            else if (conditionText == "MINT") condition = MINT;
            else {
                std::cerr << "Invalid card condition on line " << lineNumber << '\n';
                for (std::size_t i = 0; i < loaded.size(); ++i) delete loaded[i];
                return false;
            }
            item = new SingleCard(name, purchase, market, quantity, condition, setName, number);
        } else if (type == "sealed" && conditionText == "-") {
            item = new SealedProduct(name, purchase, market, quantity);
        } else {
            std::cerr << "Unknown item type or invalid sealed condition on line " << lineNumber << '\n';
            for (std::size_t i = 0; i < loaded.size(); ++i) delete loaded[i];
            return false;
        }
        loaded.push_back(item);
        CardInfo info = {setName, number};
        infoList.push_back(info);
    }
    if (loaded.empty()) {
        std::cerr << "Collection file contains no records.\n";
        return false;
    }
    // Swap in the new records only after the complete file passes validation.
    for (std::size_t i = 0; i < collectibles_.size(); ++i) delete collectibles_[i];
    collectibles_.swap(loaded);
    cardInfo_.swap(infoList);
    return true;
}

void Collection::addCardsToSetTracker(SetTracker& tracker, const std::string& setName) const {
    for (std::size_t i = 0; i < cardInfo_.size(); ++i)
        if (cardInfo_[i].setName == setName && cardInfo_[i].cardNumber > 0)
            tracker.addCard(cardInfo_[i].cardNumber);
}
double Collection::totalMarketValue() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < collectibles_.size(); ++i) sum += collectibles_[i]->getMarketValue();
    return sum;
}
double Collection::totalSpent() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < collectibles_.size(); ++i) sum += collectibles_[i]->getTotalCost();
    return sum;
}
double Collection::profit() const { return totalMarketValue() - totalSpent(); }
double Collection::returnPercent() const { return totalSpent() == 0.0 ? 0.0 : 100.0 * profit() / totalSpent(); }
double Collection::sealedValue() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < collectibles_.size(); ++i)
        if (collectibles_[i]->getType() == "sealed") sum += collectibles_[i]->getMarketValue();
    return sum;
}
double Collection::singleValue() const {
    double sum = 0.0;
    for (std::size_t i = 0; i < collectibles_.size(); ++i)
        if (collectibles_[i]->getType() == "single") sum += collectibles_[i]->getMarketValue();
    return sum;
}
std::size_t Collection::size() const { return collectibles_.size(); }
bool Collection::writeReport(const std::string& filename) const {
    std::ofstream out(filename.c_str());
    if (!out) return false;
    out << *this;
    return static_cast<bool>(out);
}
std::ostream& operator<<(std::ostream& out, const Collection& collection) {
    out << std::fixed << std::setprecision(2)
        << "Collection records: " << collection.size() << '\n'
        << "Market value: $" << collection.totalMarketValue() << '\n'
        << "Total spent: $" << collection.totalSpent() << '\n'
        << "Profit/loss: $" << collection.profit() << '\n'
        << "Return: " << collection.returnPercent() << "%\n"
        << "Individual card value: $" << collection.singleValue() << '\n'
        << "Sealed product value: $" << collection.sealedValue() << '\n';
    return out;
}
}
