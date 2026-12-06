#ifndef SEALEDPRODUCT_H
#define SEALEDPRODUCT_H

#include "Collectible.h"

class SealedProduct : public Collectible
{
public:
    SealedProduct(const std::string& name,
                  double purchasePrice,
                  double marketPrice,
                  int quantity);

    double getMarketValue() const;
    std::string getType() const;
};

#endif