#include "Call.h"


void Call::displayInfo() const {
    std::cout << "Звонок в " << city
          << " | Длительность: " << duration << " мин"
          << " | Тип: " << callTypeToString(type)
          << " | Время: " << dateTime << "\n";
}

#define CALL_H


