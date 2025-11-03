#include <string>

#ifndef BILLINGSTRATEGY_H
#define BILLINGSTRATEGY_H

class BillingStrategy {
public:
    virtual ~BillingStrategy() = default;
    virtual double calculateCost(double baseCost, int minutes) const = 0;
    virtual std::string getStrategyName() const = 0;
};


#endif //BILLINGSTRATEGY_H
