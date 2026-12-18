#pragma once
#ifndef MONSTRE_H
#define MONSTRE_H

#include <iostream>
#include <string>
#include <vector>
#include "ActionACT.h"

using namespace std;

class Monstre {
private:
    string nom;
    string categorie;
    int hpActuel;
    int hpMax;
    int attaque;
    int defense;
    int mercy;
    int mercyObjectif;
    vector<ActionACT> actionsDisponibles;

public:
    Monstre(string nom, string categorie, int hpMax, int attaque, int defense, int mercyObjectif, vector<ActionACT> actionsDisponibles);

    int getHpMax();
    int getMercy();
    int getHpActuel();
    string getCategorie();
    int getMercyObjectif();
    string getNom();
    vector<ActionACT>& getActionsDisponibles();
    int setHpActuel(int hp);
    string getCategory();
    int getAttaque();
    int getDefense();

    bool estVivant();
    void modifierMercy(int valeur);
    void setMercy(int nouvellemercy);
    void recevoirDegats(int degats);
};

#endif
