#ifndef TARIFF_H
#define TARIFF_H

#include <iostream>
#include "BillingStrategy.h"
#include <memory>

class TariffAtc {

private:
    std::string name;
    double baseCostPerMinute;
    std::unique_ptr<BillingStrategy> strategy;

public:
    TariffAtc(const std::string& tariffName, double cost, std::unique_ptr<BillingStrategy> billingStrategy)
        : name(tariffName), baseCostPerMinute(cost), strategy(std::move(billingStrategy)) {}

    TariffAtc(const TariffAtc&) = delete;
    TariffAtc& operator=(const TariffAtc&) = delete;

    TariffAtc(TariffAtc&&) = default;
    TariffAtc& operator=(TariffAtc&&) = default;

    double calculateCost(int minutes) const;

    void setStrategy(std::unique_ptr<BillingStrategy> newStrategy);

    std::string getName() const;
    double getBaseCost() const;
    std::string getStrategyName() const;

    void displayInfo() const;
};

#endif


