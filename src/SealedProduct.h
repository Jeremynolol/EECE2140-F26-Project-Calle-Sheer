/*
 * Author(s):    Jeremy Calle
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         SealedProduct.h
 * Description:  Declares the SealedProduct derived class
 *               and its valuation functions.
 */

#ifndef SEALEDPRODUCT_H
#define SEALEDPRODUCT_H

#include "Collectible.h"

class SealedProduct : public Collectible
{
public:
// Initializes a sealed product with its name, purchase
// price per item, market price per item and quantity
    SealedProduct(const std::string& name,
    double purchasePrice, double marketPrice, int quantity);

    // Returns the total market value of all sealed units
    double getMarketValue() const;

    // Returns "sealed" as the collectible type
    std::string getType() const;
};

#endif