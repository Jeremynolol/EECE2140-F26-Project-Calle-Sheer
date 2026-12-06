#ifndef SET_TRACKER_H
#define SET_TRACKER_H

#include <cstddef>
#include <string>

namespace pokemon {

class SetTracker {
public:
    SetTracker(const std::string& setName, int totalCards);
    SetTracker(const SetTracker& other);
    SetTracker& operator=(const SetTracker& other);
    ~SetTracker();
    bool addCard(int cardNumber);
    bool hasCard(int cardNumber) const;
    int ownedCount() const;
    int totalCards() const;
    double completionPercent() const;
    int* missingCards(std::size_t& count) const;
    const std::string& setName() const;

private:
    std::string setName_;
    int totalCards_;
    bool* owned_;
    int ownedCount_;
};

}
#endif
