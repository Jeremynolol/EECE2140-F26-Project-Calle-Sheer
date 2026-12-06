#include "SingleCard.h"

SingleCard::SingleCard(const std::string& name,
                       double purchasePrice,
                       double marketPrice,
                       int quantity,
                       Condition condition,
                       const std::string& setName,
                       int cardNumber)
    : Collectible(name, purchasePrice, marketPrice, quantity),
      condition(condition),
      setName(setName),
      cardNumber(cardNumber)
{
}

double SingleCard::getMarketValue() const
{
    double multiplier = 1.0;

    if (condition == POOR)
        multiplier = 0.40;
    else if (condition == PLAYED)
        multiplier = 0.60;
    else if (condition == LIGHTLY_PLAYED)
        multiplier = 0.80;
    else if (condition == NEAR_MINT)
        multiplier = 0.90;
    else if (condition == MINT)
        multiplier = 1.0;

    return getMarketPrice() * multiplier * getQuantity();
}

std::string SingleCard::getType() const
{
    return "single";
}