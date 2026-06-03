#include "pokedex.h"
#include "menu.h"

int main() {
    Pokedex myPokedex;
    myPokedex.Pokemon_Init();
    pokedex_enter(myPokedex);
    return 0;
}
