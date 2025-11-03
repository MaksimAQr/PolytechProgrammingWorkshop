cmake_minimum_required(VERSION 3.30)
project(Lab1_course2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Lab1_course2 main.cpp
        ATS.cpp
        ATS.h
        ATC_SubClasses/Client.cpp
        ATC_SubClasses/Call.cpp
        ATC_SubClasses/TariffAtc.cpp
        ATC_SubClasses/ATS_Enum.h
        ATC_SubClasses/Call.h
        ATC_SubClasses/Client.h
        ATC_SubClasses/TariffAtc.h
        ATC_SIngletone.cpp
        ATS_SIngletone.h
        ATC_SubClasses/ATS_Enum.cpp
        ATC_inheritance/BillingStrategy.h
        ATC_inheritance/Billings.cpp
        ATC_inheritance/Billings.h
        ATC_inheritance/TariffAtc.cpp
        ATC_inheritance/TariffAtc.h
        ATC_inheritance/ATC.cpp
        ATC_inheritance/ATC.h
)
