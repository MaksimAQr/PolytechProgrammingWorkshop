#include <iostream>


#include "ATS.h"



int main() {
#define ATC
#ifdef ATC
    auto ats = new ATS();
    std::cout << "=== Созданная АТС ===" << std::endl;
    ats->inputFromConsole();
    ats->displayData();
    return 0;
#endif



}