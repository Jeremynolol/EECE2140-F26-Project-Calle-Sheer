/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        Collection.h
 * Description: Manages the collection and calculates its financial statistics.
 */

#ifndef COLLECTION_H
#define COLLECTION_H

#include <iosfwd>
#include <string>
#include <vector>

class Collectible;

namespace pokemon {

class SetTracker;

class Collection {
public:
    // Creates an empty collection.
    Collection();
    // Deletes the collectibles owned by this collection.
    ~Collection();
    // Copying is disabled because the collection owns its collectible pointers.
    Collection(const Collection&) = delete;
    // Assignment is disabled because the collection owns its collectible pointers.
    Collection& operator=(const Collection&) = delete;
    // Reads and validates collection records from a file; returns true on success.
    bool loadFromFile(const std::string& filename);
    // Adds a collectible and records its set and card number; the collection takes ownership.
    void addCollectible(Collectible* item, const std::string& setName = "", int cardNumber = 0);
    // Adds this collection's cards from the named set to the set tracker.
    void addCardsToSetTracker(SetTracker& tracker, const std::string& setName) const;
    // Returns the collection's total market value, including quantities.
    double totalMarketValue() const;
    // Returns the total purchase cost of the collection.
    double totalSpent() const;
    // Returns market value minus total purchase cost.
    double profit() const;
    // Returns profit or loss as a percentage of total purchase cost.
    double returnPercent() const;
    // Returns the total market value of sealed products.
    double sealedValue() const;
    // Returns the total market value of individual cards.
    double singleValue() const;
    // Writes collection financial statistics to a file; returns true on success.
    bool writeReport(const std::string& filename) const;
    // Returns the number of collectible records in the collection.
    std::size_t size() const;
    // Writes a summary of collection financial statistics to an output stream.
    friend std::ostream& operator<<(std::ostream& out, const Collection& collection);

private:
    struct CardInfo {
        std::string setName;
        int cardNumber;
    };
    std::vector<Collectible*> collectibles_;
    std::vector<CardInfo> cardInfo_;
};

}
#endif
