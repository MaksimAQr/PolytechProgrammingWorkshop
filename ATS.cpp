#include <iostream>
#include "ATS.h"

using namespace std;

std::string ATS::getAddress() const {
    return address;
}

std::uint32_t ATS::getConsumersCount() const {
    return consumersCount;
}

double ATS::getMonthlyFee() {
    return monthlyFee;
}

void ATS::setMonthlyFee(double monthlyFee) {
    this->monthlyFee = monthlyFee;
}

void ATS::addConsumer() {
    this->consumersCount ++;
}

void ATS::removeConsumer() {
    this->consumersCount --;
}

double ATS::calculateTotalRevenue() const {
    return this->consumersCount * this->monthlyFee;
}

void ATS::displayData() {
    cout << "АТС по адресу: " << address << "\n"
                  << "Абонентов: " << this->getConsumersCount() << "\n"
                  << "Абонентская плата: " << this->getMonthlyFee() << " руб.\n"
                  << "Общая выручка: " << this->calculateTotalRevenue() << " руб.\n";
    }

