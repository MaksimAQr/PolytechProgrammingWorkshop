//
// Created by Maksim Alexandrov on 16.10.2025.
//

#include "ATC.h"

    void InheritanceATC::addSimpleTariff(const std::string& name, double cost) {
        tariffs.push_back(std::make_unique<TariffAtc>(
            name, cost, std::make_unique<RegularBilling>()
        ));
        std::cout << "Added regular tariff: " << name << std::endl;
        tariffs_map.emplace(name, std::vector<std::string>());
    }

    void InheritanceATC::addPreferentialTariff(const std::string& name, double cost, double discount) {
        tariffs.push_back(std::make_unique<TariffAtc>(
            name, cost, std::make_unique<PreferentialBilling>(discount)
        ));
        std::cout << "Added preferential tariff: " << name << " with " << discount * 100 << "% discount" << std::endl;
        tariffs_map.emplace(name, std::vector<std::string>());
    }

    void InheritanceATC::addConsumer(const std::string& name, int minutes, std::string tariffName) {
        if (!tariffCheck(tariffName)) {
            return;
        }
        consumers.emplace(name, std::vector<std::pair<std::string, int>>());
        consumers.at(name).emplace_back(tariffName, minutes);
        std::cout << "Consumer was added succesfully" << std::endl;
    }

    bool InheritanceATC::tariffCheck(std::string tariffName) {
        auto tariff = std::ranges::find_if(tariffs, [&](const auto& tariff) {
    return tariff->getName() == tariffName;
});
        if (tariffs.end() == tariff) {
            std::cout << "No tariff found for " << tariffName << std::endl;
            return false;
        }
        return true;
    }

    void InheritanceATC::addTariffForConsumer(std::string name, int minutes, std::string tariffName) {
        if (!tariffCheck(tariffName)) {
            return;
        }
        if (!consumers.contains(name)) {
            std::cout << "Create consumer before tariff addition" << std::endl;
            return;
        }
        consumers.at(name).push_back(std::make_pair(tariffName, minutes));
        tariffs_map[tariffName].push_back(name);
        std::cout << "Tariff for " << name <<" was added succesfully" << std::endl;
    }

    void InheritanceATC::addConsumerMinutes(const std::string& name, int minutes, std::string tariffName) {
        if (!tariffCheck(tariffName)) {
            return;
        }
        if (!consumers.contains(name)) {
            std::cout << "Create consumer before minutes addition" << std::endl;
            return;
        }
        auto& it = consumers.at(name);
        auto tariff = std::ranges::find_if(it, [&](const auto& tariff) {
return tariff.first == tariffName;
});
        tariff->second += minutes;
    }

    double InheritanceATC::calculateConsumerCost(const std::string& consumerName, const std::string& tariffName) const {
        if (!consumers.contains(consumerName)) {
            std::cout << "Create consumer before" << std::endl;
            return 0.0;
        }
        auto consumerIt = consumers.at(consumerName);
        auto tariff = std::ranges::find_if(tariffs, [&](const auto& tariff) {
return tariff->getName() == tariffName;
});//Мейби сделать проверку
        int minutes = 0;
        bool hasConsumerTariff = std::ranges::any_of(consumers.at(consumerName), [&](const auto& consumer) {
            minutes = consumer.second;
            return consumer.first == tariffName;
        });
        if (!hasConsumerTariff) {
            std::cout << "There are no such tariff for " << consumerName << std::endl;
            return 0.0;
        }

        return (*tariff)->calculateCost(minutes);
    }

    double InheritanceATC::calculateTotalRevenue(const std::string& consumerName) const {
        double total = 0.0;
        if (!consumers.contains(consumerName)) {
            std::cout << "Create consumer before" << std::endl;
            return 0.0;
        }
        auto consumerIt = consumers.at(consumerName);
        for (unsigned int i = 0; i < consumerIt.size();i ++) {
            for (unsigned int j = 0; j < tariffs.size();j ++) {
                if (tariffs[j]->getName() == consumerIt[i].first) {
                    total += tariffs[j]->getBaseCost()*consumerIt[i].second;
                }
            }
        }
        return total;
    }

    double InheritanceATC::calculateAverageTariffCost() const {
        if (tariffs.empty()) return 0.0;

        double totalBaseCost = 0.0;
        for (const auto& tariff : tariffs) {
            totalBaseCost += tariff->getBaseCost();
        }
        return totalBaseCost / tariffs.size();
    }

    std::vector<std::string> InheritanceATC::getConsumers() const {
        std::vector<std::string> consumers_array;
        for (auto iter{consumers.begin()}; iter != consumers.end(); iter++) {
            consumers_array.push_back(iter->first);
        }
        return consumers_array;
    }
    int InheritanceATC::getConsumerCount() const { return consumers.size(); }
    std::vector<int> InheritanceATC::getConsumersMinutes(const std::string consumerName) const {
        std::vector<int> minutes_array;
        auto consumerIt = consumers.at(consumerName);
        for (auto iter{consumerIt.begin()}; iter != consumerIt.end(); iter++) {
            minutes_array.push_back(iter->second);
        }
        return minutes_array;
    }

    void InheritanceATC::displayAllTariffs() const {
        std::cout << "\n=== ALL TARIFFS ===" << std::endl;
        for (const auto& tariff : tariffs) {
            tariff->displayInfo();
        }
    }

    void InheritanceATC::displayAllConsumers() const {
        std::cout << "\n=== ALL CONSUMERS ===" << std::endl;
        auto consumers = getConsumers();
        for (size_t i = 0; i < consumers.size(); ++i) {
            std::cout << "Consumer: " << consumers[i] << std::endl;
        }
    }
