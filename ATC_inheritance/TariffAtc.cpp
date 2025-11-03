#include "TariffAtc.h"

double TariffAtc::calculateCost(int minutes) const {
    return strategy->calculateCost(baseCostPerMinute, minutes);
}

void TariffAtc::setStrategy(std::unique_ptr<BillingStrategy> newStrategy) {
    strategy = std::move(newStrategy);
}

std::string TariffAtc::getName() const { return name; }
double TariffAtc::getBaseCost() const { return baseCostPerMinute; }
std::string TariffAtc::getStrategyName() const { return strategy->getStrategyName(); }


void TariffAtc::displayInfo() const {
    std::cout << "Tariff: " << name
              << " | Base Cost: " << baseCostPerMinute << "/min"
              << " | Strategy: " << getStrategyName() << std::endl;
}