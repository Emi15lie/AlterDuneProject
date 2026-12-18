#pragma once
#ifndef BESTIAIRE_H
#define BESTIAIRE_H

#include <string>
using namespace std;

class Bestiaire {
private:
    string nom;
    string categorie;
    int hpMax;
    int attaque;
    int defense;
    string etat;

public:
    Bestiaire(string nom, string categorie, int hpMax, int attaque, int defense, string etat);
    Bestiaire() : nom("Inconnu"), categorie("Inconnue"), hpMax(0), attaque(0), defense(0), etat("") {}

    string getNom() const;
    string getCategorie() const;
    int gethpMax() const;
    string getEtat() const;
    int getAttaque();
    int getDefense();
    void setEtat(string nouveletat);
    void setHpMax(int nouveauhp);
    void setNom(string nouveaunom);
    void setCategorie(string nouvellecategorie);
};

#endif
