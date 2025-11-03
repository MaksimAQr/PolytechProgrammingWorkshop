#pragma once
#include "Call.h"

#ifndef CLIENT_H

class Client {

public:
    Client(int clientId, const std::string& clientSurname, const std::string& clientName, const std::string& phone)
        : id(clientId), surname(clientSurname), name(clientName), phoneNumber(phone) {}


    void addCall(const std::shared_ptr<Call>& call);

    int getId() const { return id; }
    std::string getSurname() const { return surname; }
    std::string getName() const { return name; }
    std::string getFullName() const { return surname + " " + name; }
    std::string getPhoneNumber() const { return phoneNumber; }
    const std::vector<std::shared_ptr<Call>>& getCalls() const { return calls; }

    void displayInfo() const;

    void displayCallHistory() const;

private:
    int id;
    std::string surname;
    std::string name;
    std::string phoneNumber;
    std::vector<std::shared_ptr<Call>> calls;

};
#define CLIENT_H

#endif //CLIENT_H
