#include "ATS_Enum.h"
#pragma once

#ifndef CALL_H

class Call {

public:
    Call(const std::string& callCity, int callDuration, CallType callType, const std::string& dt)
        : city(callCity), duration(callDuration), type(callType), dateTime(dt) {}


    std::string getCity() const { return city; }
    int getDuration() const { return duration; }
    CallType getType() const { return type; }
    std::string getDateTime() const { return dateTime; }

    void displayInfo() const;

private:
    std::string city;
    int duration;
    CallType type;
    std::string dateTime;

};
#define CALL_H

#endif //CALL_H
