/*
 * Author(s):    Jeremy Calle
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         SingleCard.h
 * Description:  Declares the SingleCard derived class and an
 *               enumeration for different card conditions
 */

#ifndef SINGLECARD_H
#define SINGLECARD_H

#include "Collectible.h"

// Represents the possible conditions of an individual card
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
    // Initializes a card with its name, purchase and market
    // prices per item, quantity, condition, set and card number
    SingleCard(const std::string& name, double purchasePrice, double marketPrice,
    int quantity, Condition condition, const std::string& setName, int cardNumber);

    // Returns the total market value adjusted for
    // card condition and quantity
    double getMarketValue() const;

    // Returns "single" as the collectible type
    std::string getType() const;

private:
    Condition condition;
    std::string setName;
    int cardNumber;
};

#endif