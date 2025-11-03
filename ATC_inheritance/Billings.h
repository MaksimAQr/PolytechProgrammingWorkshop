#ifndef BILLINGS_H
#define BILLINGS_H

#include "BillingStrategy.h"
#include <string>


class RegularBilling : public BillingStrategy {
public:
    double calculateCost(double baseCost, int minutes) const override;

    std::string getStrategyName() const override;
};

class PreferentialBilling : public BillingStrategy {
private:
    double discount;

public:
    PreferentialBilling(double discountRate) : discount(discountRate) {}

    double calculateCost(double baseCost, int minutes) const override;

    std::string getStrategyName() const override;

    double getDiscount() const;
};



#endif

