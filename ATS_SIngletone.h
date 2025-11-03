#pragma once
#include "ATC_SubClasses/Client.h"
#include "ATC_SubClasses/TariffAtc.h"

#ifndef ATS_SINGLETONE_H

class ATC {

public:

    ATC(const ATC&) = delete;
    ATC& operator=(const ATC&) = delete;

    static ATC& getInstance() {
        if (instance == nullptr) {
            instance = new ATC();
        }
        return *instance;
    }


    void addTariff(const std::string& name, CallType type, double cost);

    void displayAllTariffs() const;


    void addClient(const std::string& surname, const std::string& name, const std::string& phone);

    void displayAllClients() const;


    void registerCall(const std::string& surname, const std::string& city,
                     int duration, CallType type, const std::string& dateTime);


    double calculateClientCost(const std::string& surname) const;


    double calculateTotalCost() const;


    std::shared_ptr<Client> findClientBySurname(const std::string& surname) const;


    void displayClientCallHistory(const std::string& surname) const;


    void displayStatistics() const;


    ~ATC() {
        std::cout << "АТС остановлена\n";
    }

private:
    static ATC* instance;
    static std::mutex mutex;
    std::vector<std::shared_ptr<TariffAtc>> tariffs;
    std::vector<std::shared_ptr<Client>> clients;
    int nextClientId;

    ATC() : nextClientId(1) {
        std::cout << "АТС инициализирована (Singleton)\n";
        initializeDefaultTariffs();
    }
    void initializeDefaultTariffs();

};

#define ATS_SINGLETONE_H

#endif //ATS_SINGLETONE_H
