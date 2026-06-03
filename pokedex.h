#ifndef NHF2_POKEDEX_H
#define NHF2_POKEDEX_H

#include <string>
#include "vector.h"
#include "Pokemon.h"
#include "Trainer.h"

class Pokedex {
private:
    Vector<Pokemon*> catalog;
    Trainer actualTrainer;
    bool logged;

public:
    Pokedex() : logged(false) {}
    ~Pokedex();

    Pokedex(const Pokedex&) = delete;
    Pokedex& operator=(const Pokedex&) = delete;

    void Pokemon_Init();
    bool registration(const std::string& nev);
    bool login(const std::string& nev);
    void save() const;

    const Pokemon* getCatalogPokemonByNr(int nr) const;
    const Pokemon* getCatalogPokemonByName(const std::string& name) const;
    Vector<const Pokemon*> getCatalogPokemonsByType(const std::string& type) const;

    void add_caught(int nr, char gender, bool shiny, int lvl);
    void del_caught(int nr);

    Vector<Pokemon*> searchByName(const std::string& name) const;
    Vector<Pokemon*> searchByType(const std::string& type) const;
    Vector<Pokemon*> getFiltered(int option) const;
    Vector<Pokemon*> getSorted(int option) const;

    const Trainer& getActualTrainer() const { return actualTrainer; }
    bool isLogged() const { return logged; }
};

#endif //NHF2_POKEDEX_H
