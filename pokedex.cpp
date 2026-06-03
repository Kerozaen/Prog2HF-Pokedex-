#include "pokedex.h"
#include "cp_getline.h"
#include <iostream>
#include <fstream>
#include <stdexcept>

void Pokedex::Pokemon_Init() {
    std::ifstream fajl("Pokemon_db.txt");
    if (!fajl.is_open()) return;

    std::string line;
    while (cp::getline(fajl, line)) {
        if (line.empty()) continue;

        // Csak az első 3 perjelet keressük és elmentjük, hogy hol találtuk meg ezeket
        size_t pos1 = line.find('/');
        size_t pos2 = line.find('/', pos1 + 1);
        size_t pos3 = line.find('/', pos2 + 1);

        // Ha az alap 3 perjel (Név, Sorszám, Típusok lezárása) hiányzik, a sor hibás, átugorjuk
        if (pos1 == std::string::npos || pos2 == std::string::npos || pos3 == std::string::npos) continue;

        std::string name_s = line.substr(0, pos1);
        std::string nr_s = line.substr(pos1 + 1, pos2 - pos1 - 1);
        std::string type_s = line.substr(pos2 + 1, pos3 - pos2 - 1);

        // A súlyt és az esetleges jelölést tartalmazó rész
        std::string remainder = line.substr(pos3 + 1);
        std::string weight_s;
        bool isLegendary = false;

        //"/*" jelölést keressük
        size_t star_slash_pos = remainder.find("/*");
        if (star_slash_pos != std::string::npos) {
            isLegendary = true;
            // Levágjuk a "/*" részt, hogy csak a súly maradjon
            weight_s = remainder.substr(0, star_slash_pos);
        } else {
            weight_s = remainder;
        }

        int nr = std::stoi(nr_s);

        // Súly formázása (szóközök és a "kg" eltávolítása)
        weight_s.erase(0, weight_s.find_first_not_of(" \t\r"));
        weight_s.erase(weight_s.find_last_not_of(" \t\r") + 1);
        if (weight_s.size() > 2 && weight_s.substr(weight_s.size() - 2) == "kg") {
            weight_s = weight_s.substr(0, weight_s.size() - 2);
        }
        double weight = std::stod(weight_s);

        // Típusok feldolgozása (vesszők mentén)
        Vector<std::string> types;
        size_t start = 0, comma;

        while ((comma = type_s.find(',', start)) != std::string::npos) {
            std::string t = type_s.substr(start, comma - start);
            t.erase(0, t.find_first_not_of(" \t\r")); t.erase(t.find_last_not_of(" \t\r") + 1);
            if (!t.empty()) types.push_back(t);
            start = comma + 1;
        }
        std::string t = type_s.substr(start);
        t.erase(0, t.find_first_not_of(" \t\r")); t.erase(t.find_last_not_of(" \t\r") + 1);
        if (!t.empty()) types.push_back(t);

        // Létrehozzuk a megfelelő leszármazott objektumot
        Pokemon* p = nullptr;
        if (isLegendary) p = new LegendaryPokemon(name_s, nr, types, weight);
        else p = new StandardPokemon(name_s, nr, types, weight);

        catalog.push_back(p);
    }
    fajl.close();
}

bool Pokedex::registration(const std::string& nev) {
    // Ha üres nevet kapunk, ne engedjük a regisztrációt
    if (nev.empty()) {
        return false;
    }

    // Ellenőrizzük, létezik-e már az edzők adatbázisában (Trainers_db.txt)
    std::ifstream fajl("Trainers_db.txt");
    if (fajl.is_open()) {
        std::string line;
        std::string search_target = "Trainer: " + nev;

        while (cp::getline(fajl, line)) {
            if (line == search_target || line.find(search_target) != std::string::npos) {
                std::cout << "Hiba: Ez az edzo mar letezik!\n";
                fajl.close();
                return false; // Ha már létezik, azonnal visszatérünk
            }
        }
        fajl.close();
    }

    // Új edző hozzáadása a fájl végére
    std::ofstream output("Trainers_db.txt", std::ios::app);
    if (!output.is_open()) {
        return false;
    }

    output << "Trainer: " << nev << "\n\n";
    output.close();

    // Aktuális állapot beállítása a memóriában
    actualTrainer = Trainer(nev);
    logged = true;
    return true;
}

bool Pokedex::login(const std::string& name) {
    std::ifstream fajl("Trainers_db.txt");
    if (!fajl.is_open()) return false;
    std::string line;
    bool found = false;
    while (cp::getline(fajl, line)) {
        if (line == "Trainer: " + name) {
            found = true;
            actualTrainer = Trainer(name);
            while (cp::getline(fajl, line) && line.find("////") == std::string::npos) {
                if (line.empty()) continue;
                //eltároljuk a választóvonalaknak a pozícióit
                size_t p1 = line.find('/');
                size_t p2 = line.find('/', p1 + 1);
                size_t p3 = line.find('/', p2 + 1);

                //pontosan tudjuk meddig tart a sorban a megfelelő adat így csak azt a részt másoljuk ki onnan
                int nr = std::stoi(line.substr(0, p1));
                char gender = line.substr(p1 + 1, p2 - p1 - 1)[0];
                bool shiny = (line.substr(p2 + 1, p3 - p2 - 1) == "y");
                int lvl = std::stoi(line.substr(p3 + 1));

                add_caught(nr, gender, shiny, lvl);
            }
            break;
        }
    }
    fajl.close();
    logged = found;
    return found;
}

const Pokemon* Pokedex::getCatalogPokemonByNr(int nr) const {
    for (size_t i = 0; i < catalog.size(); ++i) {
        if (catalog[i]->getNr() == nr) return catalog[i];
    }
    return nullptr;
}

void Pokedex::add_caught(int nr, char gender, bool shiny, int lvl) {
    char g = toupper(gender);
    const Pokemon* base = getCatalogPokemonByNr(nr);

    Pokemon* caught = base->clone();
    caught->setLvl(lvl);
    caught->setShiny(shiny);
    caught->setGender(g);
    actualTrainer.addPokemon(caught);
}

void Pokedex::del_caught(int nr) {
    if (!actualTrainer.removePokemon(nr)) {
        throw std::runtime_error("Nincs ilyen sorszamu Pokemonod!");
    }
}

Vector<Pokemon*> Pokedex::searchByName(const std::string& name) const {
    Vector<Pokemon*> res;
    for (Pokemon* p : actualTrainer.getPokemons()) {
        if (p->getName() == name) res.push_back(p);
    }
    return res;
}

Vector<Pokemon*> Pokedex::getSorted(int option) const {
    Vector<Pokemon*> copy;
    for (Pokemon* p : actualTrainer.getPokemons()) copy.push_back(p);

    for (size_t i = 0; i < copy.size(); ++i) {
        for (size_t j = i + 1; j < copy.size(); ++j) {
            bool swapNeeded = false;
            if (option == 1 && copy[i]->getLvl() > copy[j]->getLvl()) swapNeeded = true;
            if (option == 2 && copy[i]->getLvl() < copy[j]->getLvl()) swapNeeded = true;
            if (swapNeeded) {
                Pokemon* tmp = copy[i];
                copy[i] = copy[j];
                copy[j] = tmp;
            }
        }
    }
    return copy;
}

void Pokedex::save() const {
    if (!logged) return;
    Vector<std::string> lines;
    std::ifstream fajl("Trainers_db.txt");
    std::string c_trainer = "Trainer: " + actualTrainer.getName();
    bool modified = false;

    if (fajl.is_open()) {
        std::string line;
        while (cp::getline(fajl, line)) {
            if (line == c_trainer) {
                lines.push_back(line);
                for (const Pokemon* p : actualTrainer.getPokemons()) {
                    lines.push_back(std::to_string(p->getNr()) + "/" + p->getGender() + "/" + (p->isShiny() ? "y" : "n") + "/" + std::to_string(p->getLvl()));
                }
                lines.push_back("////////////////");
                modified = true;
                while (cp::getline(fajl, line)) { if (line == "////////////////") break; }
            } else { lines.push_back(line); }
        }
        fajl.close();
    }
    if (!modified) {
        lines.push_back(c_trainer);
        for (const Pokemon* p : actualTrainer.getPokemons()) {
            lines.push_back(std::to_string(p->getNr()) + "/" + p->getGender() + "/" + (p->isShiny() ? "y" : "n") + "/" + std::to_string(p->getLvl()));
        }
        lines.push_back("////////////////");
    }
    std::ofstream output("Trainers_db.txt", std::ios::trunc);
    for (const std::string& l : lines) output << l << "\n";
    output.close();
}

Vector<Pokemon*> Pokedex::getFiltered(int option) const {
    Vector<Pokemon*> res;
    for (Pokemon* p : actualTrainer.getPokemons()) {
        // option == 1: Csak Legendás
        if (option == 1 && p->getRarity() == "Legendary") {
            res.push_back(p);
        }
        // option == 2: Csak Standard
        if (option == 2 && p->getRarity() == "Standard") {
            res.push_back(p);
        }
    }
    return res;
}

const Pokemon* Pokedex::getCatalogPokemonByName(const std::string& name) const {
    for (size_t i = 0; i < catalog.size(); ++i) {
        if (catalog[i]->getName() == name) return catalog[i];
    }
    return nullptr;
}

Vector<Pokemon*> Pokedex::searchByType(const std::string& type) const {
    Vector<Pokemon*> res;
    for (Pokemon* p : actualTrainer.getPokemons()) {
        const Vector<std::string>& types = p->getTypes();
        for (size_t i = 0; i < types.size(); ++i) {
            if (types[i] == type) {
                res.push_back(p);
                break; // Ha megtaláltuk a típust, nem kell tovább nézni a többit
            }
        }
    }
    return res;
}

Vector<const Pokemon*> Pokedex::getCatalogPokemonsByType(const std::string& type) const {
    Vector<const Pokemon*> res;
    for (size_t i = 0; i < catalog.size(); ++i) {
        const Vector<std::string>& types = catalog[i]->getTypes();
        for (size_t j = 0; j < types.size(); ++j) {
            if (types[j] == type) {
                res.push_back(catalog[i]);
                break;
            }
        }
    }
    return res;
}

Pokedex::~Pokedex() {
    for (size_t i = 0; i < catalog.size(); ++i) {
        delete catalog[i];
    }
}
