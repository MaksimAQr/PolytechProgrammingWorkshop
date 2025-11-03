#include "Client.h"

    void Client::addCall(const std::shared_ptr<Call>& call) {
        calls.push_back(call);
    }


    void Client::displayInfo() const {
        std::cout << "Клиент #" << id << ": " << surname << " " << name
                  << " | Телефон: " << phoneNumber
                  << " | Звонков: " << calls.size() << "\n";
    }

    void Client::displayCallHistory() const {
        std::cout << "\n--- История звонков " << getFullName() << " ---\n";
        for (const auto& call : calls) {
            call->displayInfo();
        }
    }