#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <iomanip>

#ifndef ATS_ENUM_H

enum class CallType {
    LOCAL,
    INTERCITY,
    INTERNATIONAL
};

std::string callTypeToString(CallType type);

#define ATS_ENUM_H

#endif //ATS_ENUM_H
