#include "SealedProduct.h"

SealedProduct::SealedProduct(const std::string& name,
                             double purchasePrice,
                             double marketPrice,
                             int quantity)
    : Collectible(name, purchasePrice, marketPrice, quantity)
{
}

double SealedProduct::getMarketValue() const
{
    return getMarketPrice() * getQuantity();
}

std::string SealedProduct::getType() const
{
    return "sealed";
}