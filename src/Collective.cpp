#include "Collectible.h"

Collectible::Collectible(std::string theName,
                         double thePurchasePrice,
                         double theMarketPrice,
                         int theQuantity)
    : name(theName),
      purchasePrice(thePurchasePrice),
      marketPrice(theMarketPrice),
      quantity(theQuantity)
{
}

Collectible::~Collectible()
{
}

std::string Collectible::getName() const
{
    return name;
}

double Collectible::getPurchasePrice() const
{
    return purchasePrice;
}

double Collectible::getMarketPrice() const
{
    return marketPrice;
}

int Collectible::getQuantity() const
{
    return quantity;
}

double Collectible::getTotalCost() const
{
    return purchasePrice * quantity;
}

std::ostream& operator<<(std::ostream& out,
                         const Collectible& item)
{
    out << item.getName() << " | "
        << item.getType() << " | Quantity: "
        << item.getQuantity() << " | Cost: $"
        << item.getTotalCost() << " | Value: $"
        << item.getMarketValue();

    return out;
}

bool operator==(const Collectible& a,
                const Collectible& b)
{
    return a.getName() == b.getName()
        && a.getType() == b.getType();
}