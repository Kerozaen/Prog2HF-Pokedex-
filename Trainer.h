#ifndef NHF2_TRAINER_H
#define NHF2_TRAINER_H

#include <string>
#include "vector.h"
#include "Pokemon.h"

class Trainer {
private:
    std::string name;
    Vector<Pokemon*> pokemons;

    void clearPokemons() {
        for (size_t i = 0; i < pokemons.size(); ++i) {
            delete pokemons[i];
        }
    }

public:
    Trainer(std::string n = "") : name(n) {}

    ~Trainer() { clearPokemons(); }

    Trainer(const Trainer& other) : name(other.name) {
        for (size_t i = 0; i < other.pokemons.size(); ++i) {
            pokemons.push_back(other.pokemons[i]->clone());
        }
    }

    Trainer& operator=(const Trainer& other) {
        if (this != &other) {
            name = other.name;
            clearPokemons();
            pokemons = Vector<Pokemon*>();
            for (size_t i = 0; i < other.pokemons.size(); ++i) {
                pokemons.push_back(other.pokemons[i]->clone());
            }
        }
        return *this;
    }

    std::string getName() const { return name; }
    const Vector<Pokemon*>& getPokemons() const { return pokemons; }

    void addPokemon(Pokemon* p) { pokemons.push_back(p); }

    bool removePokemon(int nr) {
        for (size_t i = 0; i < pokemons.size(); ++i) {
            if (pokemons[i]->getNr() == nr) {
                delete pokemons[i];
                pokemons.erase(i);
                return true;
            }
        }
        return false;
    }
};

#endif //NHF2_TRAINER_H
