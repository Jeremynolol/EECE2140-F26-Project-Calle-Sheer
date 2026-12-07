/*
 * Author(s):    Jeremy Calle
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         Collectible.cpp
 * Description:  Implements the Collectible constructor, getters,
 *               cost calculation and overloaded operators
 */

#include "Collectible.h"

// Initializes the collectible's name, prices and quantity
Collectible::Collectible(std::string theName,
double thePurchasePrice, double theMarketPrice, int theQuantity)
: name(theName), purchasePrice(thePurchasePrice), marketPrice(theMarketPrice),
quantity(theQuantity)
{
}

// Allows proper deletion of derived objects
Collectible::~Collectible()
{
}

// Returns the name of the collectible
std::string Collectible::getName() const
{
    return name;
}

// Returns the purchase price per item
double Collectible::getPurchasePrice() const
{
    return purchasePrice;
}

// Returns the reference market price per item
double Collectible::getMarketPrice() const
{
    return marketPrice;
}

// Returns the quantity owned
int Collectible::getQuantity() const
{
    return quantity;
}

// Returns the total amount spent based on quantity
double Collectible::getTotalCost() const
{
    return purchasePrice * quantity;
}

// Displays collectible information and returns the output stream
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

// Compares two collectibles by their name and type
// Returns true if both match, otherwise false
bool operator==(const Collectible& a,
const Collectible& b)
{
    return a.getName() == b.getName()
        && a.getType() == b.getType();
}