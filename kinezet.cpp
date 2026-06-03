#include "kinezet.h"
#include <cstring>
#include <string>
#include <fstream>

void middle(const char* szoveg){
    size_t size = strlen(szoveg);
    size_t space = (48 > size) ? (48 - size) / 2 : 0;
    for(size_t size = 0; size < space; size++)
        std::cout << " ";
    std::cout << szoveg;
}

void header(const char *szoveg){
    std::cout << "************************************************";
    std::cout << "\n************                        ************";
    std::cout << "\n************         POKEDEX        ************";
    std::cout << "\n************                        ************";
    std::cout << "\n************************************************";
    std::cout << "\n------------------------------------------------\n";
    middle(szoveg);
    std::cout << "\n------------------------------------------------\n";
}

void error(){
    std::cout << "\n  --------------------------------------------------------\n";
    std::cout << "\n        *********************************************";
    std::cout << "\n        *                    KEREM                  *";
    std::cout << "\n        *                      A                    *";
    std::cout << "\n        *                 LEHETOSEGEK               *";
    std::cout << "\n        *                    KOZUL                  *";
    std::cout << "\n        *                  VALASSZON                *";
    std::cout << "\n        *********************************************";
    std::cout << "\n  --------------------------------------------------------\n";
}

void greeting(){
    std::cout << "\n  --------------------------------------------------------\n";
    std::cout << "\n        *********************************************";
    std::cout << "\n        *           KOSZONTI                        *";
    std::cout << "\n        *                   A                       *";
    std::cout << "\n        *                    POKEDEX                *";
    std::cout << "\n        *                                           *";
    std::cout << "\n        *********************************************";
    std::cout << "\n  --------------------------------------------------------\n";
}

void bye(){
    std::cout << "\n  --------------------------------------------------------\n";
    std::cout << "\n        *********************************************";
    std::cout << "\n        *         KOSZONJUK                         *";
    std::cout << "\n        *                HOGY                       *";
    std::cout << "\n        *                   MINKET                  *";
    std::cout << "\n        *                       VALASZTOTT          *";
    std::cout << "\n        *********************************************";
    std::cout << "\n  --------------------------------------------------------\n";
}
