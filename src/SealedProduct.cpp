/*
 * Author(s):    Jeremy Calle
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         SealedProduct.cpp
 * Description:  Implements the SealedProduct functions and calculates
 *               total value based on market price and quantity.
 */

#include "SealedProduct.h"

// Initializes the inherited name, prices and quantity
SealedProduct::SealedProduct(const std::string& name,
double purchasePrice,double marketPrice, int quantity)
: Collectible(name, purchasePrice, marketPrice, quantity)
{
}

// Returns the total market value of all sealed products
double SealedProduct::getMarketValue() const
{
    return getMarketPrice() * getQuantity();
}

// Returns "sealed" as the collectible type.
std::string SealedProduct::getType() const
{
    return "sealed";
}