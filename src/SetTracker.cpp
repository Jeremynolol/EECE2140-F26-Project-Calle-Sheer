/*
 * Author(s):    Abdalrhman
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:    Fall 2026
 * Assignment:  Course Project - Big Money Cardboard
 * File:        SetTracker.cpp
 * Description: Implements set tracking, completion calculations, and dynamic-array copying.
 */

#include "SetTracker.h"

namespace pokemon {
SetTracker::SetTracker(const std::string& name, int total)
    : setName_(name), totalCards_(total > 0 ? total : 0),
      owned_(totalCards_ > 0 ? new bool[totalCards_] : 0), ownedCount_(0) {
    // Start every card as missing.
    for (int i = 0; i < totalCards_; ++i) owned_[i] = false;
}
SetTracker::SetTracker(const SetTracker& other)
    : setName_(other.setName_), totalCards_(other.totalCards_),
      owned_(totalCards_ > 0 ? new bool[totalCards_] : 0), ownedCount_(other.ownedCount_) {
    // Copy the array so each tracker can change independently.
    for (int i = 0; i < totalCards_; ++i) owned_[i] = other.owned_[i];
}
SetTracker& SetTracker::operator=(const SetTracker& other) {
    if (this != &other) {
        // Copy before deleting old storage, making assignment safe for self-use.
        bool* copy = other.totalCards_ > 0 ? new bool[other.totalCards_] : 0;
        for (int i = 0; i < other.totalCards_; ++i) copy[i] = other.owned_[i];
        delete[] owned_;
        setName_ = other.setName_;
        totalCards_ = other.totalCards_;
        owned_ = copy;
        ownedCount_ = other.ownedCount_;
    }
    return *this;
}
SetTracker::~SetTracker() { delete[] owned_; }
bool SetTracker::addCard(int number) {
    if (number < 1 || number > totalCards_) return false;
    // Repeated entries count once toward set completion.
    if (!owned_[number - 1]) { owned_[number - 1] = true; ++ownedCount_; }
    return true;
}
bool SetTracker::hasCard(int number) const {
    return number >= 1 && number <= totalCards_ && owned_[number - 1];
}
int SetTracker::ownedCount() const { return ownedCount_; }
int SetTracker::totalCards() const { return totalCards_; }
double SetTracker::completionPercent() const {
    return totalCards_ == 0 ? 0.0 : 100.0 * ownedCount_ / totalCards_;
}
int* SetTracker::missingCards(std::size_t& count) const {
    count = static_cast<std::size_t>(totalCards_ - ownedCount_);
    if (count == 0) return 0;
    // Return a separate list so the caller can use it without changing the tracker.
    int* result = new int[count];
    std::size_t at = 0;
    for (int i = 0; i < totalCards_; ++i) if (!owned_[i]) result[at++] = i + 1;
    return result;
}
const std::string& SetTracker::setName() const { return setName_; }
}
