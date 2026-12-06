#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H

#include <iostream>
#include <string>

class Collectible
{
public:
    Collectible(std::string theName, double thePurchasePrice,
                double theMarketPrice, int theQuantity);

    virtual ~Collectible();

    std::string getName() const;
    double getPurchasePrice() const;
    double getMarketPrice() const;
    int getQuantity() const;
    double getTotalCost() const;

    virtual double getMarketValue() const = 0;
    virtual std::string getType() const = 0;

    friend std::ostream& operator<<(std::ostream& out,
                                   const Collectible& item);

    friend bool operator==(const Collectible& a,
                           const Collectible& b);

private:
    std::string name;
    double purchasePrice;
    double marketPrice;
    int quantity;
};

#endif