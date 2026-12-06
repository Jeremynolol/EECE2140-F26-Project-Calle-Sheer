#ifndef SINGLECARD_H
#define SINGLECARD_H

#include "Collectible.h"

enum Condition
{
    POOR = 0,
    PLAYED = 1,
    LIGHTLY_PLAYED = 2,
    NEAR_MINT = 3,
    MINT = 4
};

class SingleCard : public Collectible
{
public:
    SingleCard(const std::string& name,
               double purchasePrice,
               double marketPrice,
               int quantity,
               Condition condition,
               const std::string& setName,
               int cardNumber);

    double getMarketValue() const;
    std::string getType() const;

private:
    Condition condition;
    std::string setName;
    int cardNumber;
};

#endif