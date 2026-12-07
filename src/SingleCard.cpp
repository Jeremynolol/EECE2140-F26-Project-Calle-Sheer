/*
 * Author(s):    Jeremy Calle
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         SingleCard.cpp
 * Description:  Implements the SingleCard functions and calculates
 *               card value based on condition, price and quantity
 */

#include "SingleCard.h"

// Initializes the inherited collectible information,
// card condition, set name and card number
SingleCard::SingleCard(const std::string& name,
double purchasePrice, double marketPrice, int quantity,
Condition condition, const std::string& setName,
int cardNumber) : Collectible(name, purchasePrice, marketPrice, quantity),
condition(condition), setName(setName), cardNumber(cardNumber)
{
}

// Returns the total market value adjusted for card condition
double SingleCard::getMarketValue() const
{
    double multiplier = 1.0;

    // Adjusts the value based on the card's condition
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

// Returns "single" as the collectible type
std::string SingleCard::getType() const
{
    return "single";
}