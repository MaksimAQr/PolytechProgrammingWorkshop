#include "ATS_Enum.h"

std::string callTypeToString(CallType type) {
    switch(type) {
        case CallType::LOCAL: return "Местный";
        case CallType::INTERCITY: return "Междугородний";
        case CallType::INTERNATIONAL: return "Международный";
        default: return "Неизвестный";
    }
}
