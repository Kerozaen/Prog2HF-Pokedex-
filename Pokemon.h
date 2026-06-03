#ifndef NHF2_POKEMON_H
#define NHF2_POKEMON_H

#include <string>
#include "vector.h"

class Pokemon {
protected:
    std::string p_name;
    int p_nr;
    Vector<std::string> p_types;
    double p_weight;

    // Példány-specifikus (elkapott) adatok
    int p_lvl;
    bool p_shiny;
    char p_gender;

public:
    Pokemon(std::string nev, int nr, Vector<std::string> tipusok, double weight, int lvl = 1, bool shiny = false, char gender = 'M')
        : p_name(nev), p_nr(nr), p_types(tipusok), p_weight(weight), p_lvl(lvl), p_shiny(shiny), p_gender(gender) {}

    virtual ~Pokemon() = default;

    virtual Pokemon* clone() const = 0;
    virtual std::string getRarity() const = 0;

    std::string getName() const { return p_name; }
    int getNr() const { return p_nr; }
    const Vector<std::string>& getTypes() const { return p_types; }
    double getWeight() const { return p_weight; }
    int getLvl() const { return p_lvl; }
    bool isShiny() const { return p_shiny; }
    char getGender() const { return p_gender; }

    void setLvl(int l) { p_lvl = l; }
    void setShiny(bool s) { p_shiny = s; }
    void setGender(char g) { p_gender = g; }
};

class StandardPokemon : public Pokemon {
public:
    StandardPokemon(std::string nev, int nr, Vector<std::string> tipusok, double weight, int lvl = 1, bool shiny = false, char gender = 'M')
        : Pokemon(nev, nr, tipusok, weight, lvl, shiny, gender) {}

    Pokemon* clone() const override { return new StandardPokemon(*this); }
    std::string getRarity() const override { return "Standard"; }
};

class LegendaryPokemon : public Pokemon {
public:
    LegendaryPokemon(std::string nev, int nr, Vector<std::string> tipusok, double weight, int lvl = 1, bool shiny = false, char gender = 'M')
        : Pokemon(nev, nr, tipusok, weight, lvl, shiny, gender) {}

    Pokemon* clone() const override { return new LegendaryPokemon(*this); }
    std::string getRarity() const override { return "Legendary"; }
};

#endif //NHF2_POKEMON_H
