#include "Billings.h"


double RegularBilling::calculateCost(double baseCost, int minutes) const{
    return baseCost * minutes;
}

std::string RegularBilling::getStrategyName() const  {
    return "Regular";
}


double PreferentialBilling::calculateCost(double baseCost, int minutes) const {
    return (baseCost * minutes) * discount;
}

std::string PreferentialBilling::getStrategyName() const {
    return "Preferential (Discount: " + std::to_string((1 - discount) * 100) + "%)";
}

double PreferentialBilling::getDiscount() const { return discount; }