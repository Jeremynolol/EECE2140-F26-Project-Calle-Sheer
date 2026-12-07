/*
 * Author(s):    Jeremy Calle
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - Big Money Cardboard
 * File:         Collectible.h
 * Description:  Declares the abstract base class for collectibles
 *               and their common variables and functions.
 */

#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H

#include <iostream>
#include <string>

class Collectible
{
public:
    // Initializes the collectible with its name, purchase price,
    // market price per item and quantity
    Collectible(std::string theName, double thePurchasePrice,
    double theMarketPrice, int theQuantity);

    // Allows derived objects to be properly deleted
    virtual ~Collectible();

    // Returns the name of the collectible
    std::string getName() const;

    // Returns the purchase price per item
    double getPurchasePrice() const;

    // Returns the reference market price per item
    double getMarketPrice() const;

    // Returns the quantity owned
    int getQuantity() const;

    // Returns the total amount spent on the collectible
    double getTotalCost() const;

    // Returns the total market value based on collectible type
    virtual double getMarketValue() const = 0;

    // Returns the type of collectible.
    virtual std::string getType() const = 0;

    // Displays the item's information to out
    // Returns the output stream
    friend std::ostream& operator<<(std::ostream& out,
    const Collectible& item);

    // Compares the names and types of collectibles a and b
    // Returns true if they match and false otherwise
    friend bool operator==(const Collectible& a, const Collectible& b);

private:
    std::string name;
    double purchasePrice;
    double marketPrice;
    int quantity;
};

#endif