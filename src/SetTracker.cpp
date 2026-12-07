/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        SetTracker.cpp
 * Description: Tracks owned cards with a dynamic array and calculates set completion.
 */

#include "SetTracker.h"

namespace pokemon {

SetTracker::SetTracker(const std::string& name, int total)
{
    setName_ = name;

    if (total > 0)
        totalCards_ = total;
    else
        totalCards_ = 0;

    ownedCount_ = 0;

    if (totalCards_ > 0)
        owned_ = new bool[totalCards_];
    else
        owned_ = 0;

    // Start with every card marked as missing.
    for (int i = 0; i < totalCards_; i++)
        owned_[i] = false;
}

SetTracker::SetTracker(const SetTracker& other)
{
    setName_ = other.setName_;
    totalCards_ = other.totalCards_;
    ownedCount_ = other.ownedCount_;

    // Give the copy its own array, then copy each card's status.
    if (totalCards_ > 0) {
        owned_ = new bool[totalCards_];
        for (int i = 0; i < totalCards_; i++)
            owned_[i] = other.owned_[i];
    } else {
        owned_ = 0;
    }
}

SetTracker& SetTracker::operator=(const SetTracker& other)
{
    if (this != &other) {
        bool* newOwned = 0;

        // Copy first so assigning an object to itself is safe.
        if (other.totalCards_ > 0) {
            newOwned = new bool[other.totalCards_];
            for (int i = 0; i < other.totalCards_; i++)
                newOwned[i] = other.owned_[i];
        }

        delete[] owned_;
        setName_ = other.setName_;
        totalCards_ = other.totalCards_;
        ownedCount_ = other.ownedCount_;
        owned_ = newOwned;
    }

    return *this;
}

SetTracker::~SetTracker()
{
    delete[] owned_;
}

bool SetTracker::addCard(int number)
{
    if (number < 1 || number > totalCards_)
        return false;

    // Count a card only the first time it is added.
    if (owned_[number - 1] == false) {
        owned_[number - 1] = true;
        ownedCount_++;
    }

    return true;
}

bool SetTracker::hasCard(int number) const
{
    if (number < 1 || number > totalCards_)
        return false;

    return owned_[number - 1];
}

int SetTracker::ownedCount() const
{
    return ownedCount_;
}

int SetTracker::totalCards() const
{
    return totalCards_;
}

double SetTracker::completionPercent() const
{
    if (totalCards_ == 0)
        return 0.0;

    return 100.0 * ownedCount_ / totalCards_;
}

int* SetTracker::missingCards(std::size_t& count) const
{
    count = static_cast<std::size_t>(totalCards_ - ownedCount_);

    if (count == 0)
        return 0;

    // The caller owns this result array and deletes it when finished.
    int* missing = new int[count];
    std::size_t position = 0;

    for (int i = 0; i < totalCards_; i++) {
        if (owned_[i] == false) {
            missing[position] = i + 1;
            position++;
        }
    }

    return missing;
}

const std::string& SetTracker::setName() const
{
    return setName_;
}

}
