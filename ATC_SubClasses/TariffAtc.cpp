#include "TariffAtc.h"


void TariffAtc::displayData() const {
    std::cout << "Тариф: " << name
              << " | Тип: " << callTypeToString(type)
              << " | Стоимость: " << costPerMinute << " руб/мин\n";
}
