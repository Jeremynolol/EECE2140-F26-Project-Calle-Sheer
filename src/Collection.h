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
    Collection();
    ~Collection();
    Collection(const Collection&) = delete;
    Collection& operator=(const Collection&) = delete;
    bool loadFromFile(const std::string& filename);
    void addCollectible(Collectible* item, const std::string& setName = "", int cardNumber = 0);
    void addCardsToSetTracker(SetTracker& tracker, const std::string& setName) const;
    double totalMarketValue() const;
    double totalSpent() const;
    double profit() const;
    double returnPercent() const;
    double sealedValue() const;
    double singleValue() const;
    bool writeReport(const std::string& filename) const;
    std::size_t size() const;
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
