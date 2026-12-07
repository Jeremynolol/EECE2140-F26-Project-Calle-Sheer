/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        SetTracker.h
 * Description: Tracks owned cards and completion for one Pokémon set.
 */

#ifndef SET_TRACKER_H
#define SET_TRACKER_H

#include <cstddef>
#include <string>

namespace pokemon {

class SetTracker {
public:
    // Creates a tracker for a set with the given number of cards.
    SetTracker(const std::string& setName, int totalCards);
    // Creates a deep copy of another set tracker.
    SetTracker(const SetTracker& other);
    // Replaces this tracker with a deep copy; safely handles self-assignment.
    SetTracker& operator=(const SetTracker& other);
    // Releases the dynamically allocated card ownership array.
    ~SetTracker();
    // Marks a card number as owned; returns false if the number is outside the set.
    bool addCard(int cardNumber);
    // Returns whether the specified valid card number is owned.
    bool hasCard(int cardNumber) const;
    // Returns how many distinct cards are owned.
    int ownedCount() const;
    // Returns the total number of cards in the set.
    int totalCards() const;
    // Returns the percentage of cards in the set that are owned.
    double completionPercent() const;
    // Returns missing card numbers in a new array; the caller must use delete[].
    int* missingCards(std::size_t& count) const;
    // Returns the set name tracked by this object.
    const std::string& setName() const;

private:
    std::string setName_;
    int totalCards_;
    bool* owned_;
    int ownedCount_;
};

}
#endif
