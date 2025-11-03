#include "ATS_SIngletone.h"

    void ATC::initializeDefaultTariffs() {
        tariffs.push_back(std::make_shared<TariffAtc>("Базовый", CallType::LOCAL, 1.5));
        tariffs.push_back(std::make_shared<TariffAtc>("Межгород", CallType::INTERCITY, 5.0));
        tariffs.push_back(std::make_shared<TariffAtc>("Международный", CallType::INTERNATIONAL, 15.0));
    }

    void ATC::addTariff(const std::string& name, CallType type, double cost) {
        tariffs.push_back(std::make_shared<TariffAtc>(name, type, cost));
        std::cout << "Добавлен новый тариф: " << name << "\n";
    }

    void ATC::displayAllTariffs() const {
        std::cout << "\n=== ДОСТУПНЫЕ ТАРИФЫ ===\n";
        for (const auto& tariff : tariffs) {
            tariff->displayData();
        }
    }


    void ATC::addClient(const std::string& surname, const std::string& name, const std::string& phone) {
        auto client = std::make_shared<Client>(nextClientId++, surname, name, phone);
        clients.push_back(client);
        std::cout << "Добавлен клиент: " << client->getFullName() << "\n";
    }

    void ATC::displayAllClients() const {
        std::cout << "\n=== ЗАРЕГИСТРИРОВАННЫЕ КЛИЕНТЫ ===\n";
        for (const auto& client : clients) {
            client->displayInfo();
        }
    }


    void ATC::registerCall(const std::string& surname, const std::string& city,
                     int duration, CallType type, const std::string& dateTime) {
        auto client = findClientBySurname(surname);
        if (client) {
            auto call = std::make_shared<Call>(city, duration, type, dateTime);
            client->addCall(call);
            std::cout << "Зарегистрирован звонок для " << client->getFullName() << "\n";
        } else {
            std::cout << "Клиент с фамилией '" << surname << "' не найден!\n";
        }
    }


    double ATC::calculateClientCost(const std::string& surname) const {
        double totalCost = 0.0;
        auto client = findClientBySurname(surname);
        
        if (client) {
            for (const auto& call : client->getCalls()) {

                for (const auto& tariff : tariffs) {
                    if (tariff->getType() == call->getType()) {
                        totalCost += call->getDuration() * tariff->getCostPerMinute();
                        break;
                    }
                }
            }
        }
        return totalCost;
    }


    double ATC::calculateTotalCost() const {
        double totalCost = 0.0;
        
        for (const auto& client : clients) {
            totalCost += calculateClientCost(client->getSurname());
        }
        
        return totalCost;
    }


    std::shared_ptr<Client> ATC::findClientBySurname(const std::string& surname) const {
        auto it = std::find_if(clients.begin(), clients.end(),
            [&surname](const std::shared_ptr<Client>& client) {
                return client->getSurname() == surname;
            });
        
        return (it != clients.end()) ? *it : nullptr;
    }


    void ATC::displayClientCallHistory(const std::string& surname) const {
        auto client = findClientBySurname(surname);
        if (client) {
            client->displayCallHistory();
            double cost = calculateClientCost(surname);
            std::cout << "Общая стоимость звонков: " << std::fixed << std::setprecision(2) 
                      << cost << " руб.\n";
        } else {
            std::cout << "Клиент с фамилией '" << surname << "' не найден!\n";
        }
    }


    void ATC::displayStatistics() const {
        std::cout << "\n=== СТАТИСТИКА АТС ===\n";
        std::cout << "Количество клиентов: " << clients.size() << "\n";
        std::cout << "Количество тарифов: " << tariffs.size() << "\n";
        
        int totalCalls = 0;
        for (const auto& client : clients) {
            totalCalls += client->getCalls().size();
        }
        std::cout << "Всего звонков: " << totalCalls << "\n";
        std::cout << "Общая стоимость всех звонков: " << std::fixed << std::setprecision(2) 
                  << calculateTotalCost() << " руб.\n";
    }



ATC* ATC::instance = nullptr;
