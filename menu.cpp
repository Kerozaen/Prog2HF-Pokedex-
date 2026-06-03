#include "menu.h"
#include "cp_getline.h"
#include "kinezet.h"
#include <iostream>
#include <stdexcept>

void pokedex_enter(Pokedex& pokedex) {
    int option;
    do {
        header("Belepes");
        std::cout << "\n\n";
        middle("1. Belepes letezokent\n");
        middle("2. Uj edzo regisztracioja\n");
        middle("3. Kilepes\n");
        std::cout << "=> ";
        if (!(std::cin >> option)) {
            if (std::cin.eof()) { pokedex.save(); return; }
            std::cin.clear(); std::cin.ignore(10000, '\n');
            continue;
        }
        std::string name;
        switch (option) {
            case 1:
                std::cout << "Adja meg az edzo nevet: ";
                std::cin.ignore(10000, '\n');
                cp::getline(std::cin, name);
                if (pokedex.login(name)){
                    greeting();
                    pokedex_main(pokedex);
                }
                else {
                    std::cout << "Nincs ilyen nevu edzo regisztralva!\n";
                }
                break;
            case 2:
                std::cout << "Adja meg az uj edzo nevet: ";
                std::cin.ignore(10000, '\n');
                cp::getline(std::cin, name);
                pokedex.registration(name);
                break;
            case 3: return;
            default: break;
        }
    } while (option != 3);
}

void pokedex_main(Pokedex& pdex) {
    int option;
    do {
        header("Fomenu");
        std::cout << "\n";
        middle("1. Elfogott Pokemon Hozzaadasa\n");
        middle("2. Elfogott Pokemon Elengedese (Torles)\n");
        middle("3. Kereses\n");
        middle("4. Listazas\n");
        middle("5. Kilepes\n");
        std::cout << "=> ";
        if (!(std::cin >> option)) { std::cin.clear(); std::cin.ignore(10000, '\n'); continue; }
        switch (option) {
            case 1: pokedex_add(pdex); break;
            case 2: pokedex_del(pdex); break;
            case 3: pokedex_search(pdex); break;
            case 4: pokedex_list(pdex); break;
            case 5:
                pdex.save();
                bye();
                return;
            default: break;
        }
    } while (option != 5);
}

void pokedex_add(Pokedex& pdex) {
    int nr;
    char gender;
    char shiny_ans;
    bool shiny;
    int lvl;

    std::cout << "\n=== UJ ELFOGOTT POKEMON HOZZAADASA ===\n";

    bool exists;
    do {
        exists = false;
        std::cout << "Adja meg a Pokemon pokedex szamat: ";
        if (!(std::cin >> nr)) {
            if (std::cin.eof()) return;
            std::cin.clear(); std::cin.ignore(10000, '\n');
            continue;
        }

        // Ellenőrizzük, hogy egyáltalán létezik-e a pokemon
        if (pdex.getCatalogPokemonByNr(nr) == nullptr) {
            std::cout << "HIBA: Nincs ilyen sorszamu Pokemon a katalogusban!\n";
            exists = true; // Újra bekérjük
            continue;
        }

        // Ellenőrizzük, hogy a felhasználónak megvan-e már
        for (const Pokemon* p : pdex.getActualTrainer().getPokemons()) {
            if (p->getNr() == nr) {
                std::cout << "HIBA: Ez a Pokemon (Pokedex szam: " << nr << ") mar szerepel az On listajaban!\n";
                exists = true;
            }
        }
    } while (exists == true);

    std::cin.ignore(10000, '\n');

    do {
        std::cout << "Adja meg a nemet (M / F): ";
        if (!(std::cin >> gender)) {
            if (std::cin.eof()) return;
            std::cin.clear(); std::cin.ignore(10000, '\n');
            gender = 'X'; // Érvénytelenítés a ciklusban maradáshoz
            continue;
        }
        std::cin.ignore(10000, '\n');
        gender = toupper(gender);
        if (gender != 'M' && gender != 'F') {
            std::cout << "HIBA: Ervenytelen nem! Csak 'M' vagy 'F' adhato meg.\n";
        }
    } while (gender != 'M' && gender != 'F');

    do {
        std::cout << "Csillogos? (I / N): ";
        if (!(std::cin >> shiny_ans)) {
            if (std::cin.eof()) return;
            std::cin.clear(); std::cin.ignore(10000, '\n');
            shiny_ans = 'X';
            continue;
        }
        std::cin.ignore(10000, '\n');
        shiny_ans = toupper(shiny_ans);
        if (shiny_ans == 'Y') shiny_ans = 'I'; // angol y = igen

        if (shiny_ans != 'I' && shiny_ans != 'N') {
            std::cout << "HIBA: Ervenytelen valasz! Csak 'I' vagy 'N' adhato meg.\n";
        }
    } while (shiny_ans != 'I' && shiny_ans != 'N');

    shiny = (shiny_ans == 'I');

    do {
        std::cout << "Adja meg a Pokemon szintjet (1-100): ";
        if (!(std::cin >> lvl)) {
            if (std::cin.eof()) return;
            std::cin.clear(); std::cin.ignore(10000, '\n');
            lvl = -1;
            continue;
        }
        std::cin.ignore(10000, '\n');
        if (lvl < 1 || lvl > 100) {
            std::cout << "HIBA: A szintnek 1 es 100 kozott kell lennie!\n";
        }
    } while (lvl < 1 || lvl > 100);

    //Hozzáadjuk és mentünk
    try {
        pdex.add_caught(nr, gender, shiny, lvl);
        pdex.save();
        std::cout << "\n>> Pokemon sikeresen regisztralva az edzohoz! <<\n";
    } catch (const std::runtime_error& e) {
        // Ha valami véletlenül mégis átcsúszna a validáción, itt elkapjuk
        std::cerr << "Varatlan hiba: " << e.what() << "\n";
    }
}

void pokedex_del(Pokedex& pdex) {
    std::cout << "\n=== POKEMON ELENGEDESE ===\n";

    //Lekérjük az edző jelenlegi Pokémonjait
    const Vector<Pokemon*>& myPokemons = pdex.getActualTrainer().getPokemons();

    //Ha üres a lista, jelezzük és kilépünk
    if (myPokemons.empty()) {
        std::cout << "Jelenleg egyetlen Pokemonod sincs. Nincs mit elengedni!\n";
        return;
    }

    //Ha vannak Pokémonok, kilistázzuk őket, hogy a felhasználó lássa mik közül választhat
    std::cout << "--- Jelenlegi Pokemonjaid ---\n";
    for (const Pokemon* p : myPokemons) {
        std::cout << "#" << p->getNr() << " " << p->getName() << " | Lvl: " << p->getLvl() << "\n";
    }
    std::cout << "-----------------------------\n";

    int del_nr;
    std::cout << "Adja meg az elengedni kivant Pokemon Pokedex szamat: ";

    if (!(std::cin >> del_nr)) {
        std::cin.clear(); std::cin.ignore(10000, '\n');
        return;
    }
    std::cin.ignore(10000, '\n');

    // 5. Törlést végrehajtjuk és mentünk
    try {
        pdex.del_caught(del_nr);
        pdex.save();
        std::cout << "\n>> Pokemon sikeresen elengedve! <<\n";
    } catch (const std::runtime_error& e) {
        std::cerr << "Hiba: " << e.what() << "\n";
    }
}

void pokedex_search(Pokedex& pdex) {
    int opt;
    std::cout << "\n=== POKEMON KERESESE ===\n";
    std::cout << "1. Kereses nev alapjan\n";
    std::cout << "2. Kereses tipus alapjan\n";
    std::cout << "Valasszon opciot: ";

    if (!(std::cin >> opt)) {
        std::cin.clear(); std::cin.ignore(10000, '\n');
        return;
    }
    std::cin.ignore(10000, '\n'); // Puffertörlés a getline előtt

    if (opt == 1) {
        std::cout << "Adja meg a keresett Pokemon nevet: ";
        std::string name;
        cp::getline(std::cin, name);

        Vector<Pokemon*> res = pdex.searchByName(name);
        std::cout << "\n--- Sajat elkapott talalatok ---\n";
        if (res.empty()) {
            std::cout << "Nincs ilyen nevu elkapott Pokemonod.\n";
        } else {
            for (const Pokemon* p : res) {
                std::cout << "-> TALALAT: #" << p->getNr() << " " << p->getName()
                          << " [" << p->getRarity() << "] | Lvl: " << p->getLvl()
                          << " | Nem: " << p->getGender() << "\n";
            }
        }

        std::cout << "\n=== KERESETT POKEMON ALTALANOS ADATAI ===\n";
        const Pokemon* base = pdex.getCatalogPokemonByName(name);
        if (base != nullptr) {
            std::cout << "-> TALALAT: #" << base->getNr() << " " << base->getName()
                      << " | Suly: " << base->getWeight() << "kg\n";

            std::cout << " | Tipus: ";
            const Vector<std::string>& types = base->getTypes();
            for (size_t i = 0; i < types.size(); ++i) {
                std::cout << types[i];
                if (i < types.size() - 1) std::cout << ", ";
            }
            std::cout << "\n";
        } else {
            std::cout << "Nincs ilyen nevu Pokemon a Pokedex altalanos adatbazisaban!\n";
        }
        std::cout << "-----------------------------------------\n";

    } else if (opt == 2) {
        std::cout << "Adja meg a keresett tipust (pl. Fire, Water, Grass): ";
        std::string type;
        cp::getline(std::cin, type);

        Vector<Pokemon*> res = pdex.searchByType(type);
        std::cout << "\n--- Sajat elkapott talalatok (" << type << ") ---\n";
        if (res.empty()) {
            std::cout << "Nincs ilyen tipusu elkapott Pokemonod.\n";
        } else {
            for (const Pokemon* p : res) {
                std::cout << "-> TALALAT: #" << p->getNr() << " " << p->getName()
                          << " [" << p->getRarity() << "] | Lvl: " << p->getLvl() << "\n";
            }
        }
        std::cout << "----------------------------------------\n";
    } else {
        std::cout << "Ervenytelen opcio!\n";
    }
}

void pokedex_list(Pokedex& pdex) {
    int opt;
    std::cout << "\n=== POKEMONOK LISTAZASA ===\n";
    std::cout << "1. Novekvo szint szerint\n";
    std::cout << "2. Csokkeno szint szerint\n";
    std::cout << "3. Csak Legendas Pokemonok mutatasa\n";
    std::cout << "4. Csak Standard Pokemonok mutatasa\n";
    std::cout << "Valasszon opciot: ";

    if (!(std::cin >> opt)) {
        std::cin.clear(); std::cin.ignore(10000, '\n');
        return;
    }
    std::cin.ignore(10000, '\n');

    Vector<Pokemon*> list;

    // Elágaztatjuk, hogy a rendezést vagy a szűrést hívjuk meg
    if (opt == 1 || opt == 2) {
        list = pdex.getSorted(opt);
    } else if (opt == 3 || opt == 4) {
        //Mivel a szűrésnél is két lehetőség van ezért használjuk a lehetőség-2-t, hogy megfelelő
        //opciót futtassunk le
        list = pdex.getFiltered(opt - 2);
    } else {
        std::cout << "Ervenytelen opcio!\n";
        return;
    }

    std::cout << "\n--- Kert Pokemonok ---\n";
    if (list.empty()) {
        std::cout << "Nincs a felteteleknek megfelelo Pokemonod.\n";
    } else {
        for (const Pokemon* p : list) {
            std::cout << "#" << p->getNr() << " " << p->getName()
                      << " [" << p->getRarity() << "] | Lvl: " << p->getLvl() << "\n";
        }
    }
    std::cout << "----------------------\n";
}
