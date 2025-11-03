#ifndef ATC_H
#define ATC_H

#include "TariffAtc.h"
#include "Billings.h"
#include <vector>
#include <memory>
#include <string>
#include <map>
#include <algorithm>

class InheritanceATC {
private:
    std::vector<std::unique_ptr<TariffAtc>> tariffs;
    std::map<std::string, std::vector<std::string>> tariffs_map;
    std::map<std::string, std::vector<std::pair<std::string, int>>> consumers;

public:

    void addSimpleTariff(const std::string& name, double cost);
    
    void addPreferentialTariff(const std::string& name, double cost, double discount);

    void addConsumer(const std::string& name, int minutes, std::string tariffName);

    bool tariffCheck(std::string tariffName);

    void addTariffForConsumer(std::string name, int minutes, std::string tariffName);

    void addConsumerMinutes(const std::string& name, int minutes, std::string tariffName);

    double calculateConsumerCost(const std::string& consumerName, const std::string& tariffName) const ;
    
    double calculateTotalRevenue(const std::string& consumerName) const ;
    
    double calculateAverageTariffCost() const;

    std::vector<std::string> getConsumers() const;
    int getConsumerCount() const;
    std::vector<int> getConsumersMinutes(const std::string consumerName) const;

    void displayAllTariffs() const;
    
    void displayAllConsumers() const;
};

#endif