#pragma once
#include "Call.h"

#ifndef TARIFF_H

class TariffAtc {
public:
    TariffAtc(const std::string& tariffName, CallType callType, double cost)
        : name(tariffName), type(callType), costPerMinute(cost) {}


    std::string getName() const { return name; }
    CallType getType() const { return type; }
    double getCostPerMinute() const { return costPerMinute; }
    void displayData() const;

private:
    std::string name;
    CallType type;
    double costPerMinute;

};
#define TARIFF_H

#endif //TARIFF_H
