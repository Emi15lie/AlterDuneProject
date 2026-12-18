#pragma once
#ifndef COMBAT_H
#define COMBAT_H

#include <string>
#include <vector>
#include <random>
#include "Monstre.h"
#include "Joueur.h"
#include "ActionACT.h"
#include "Item.h"
#include "Bestiaire.h"

using namespace std;

class Combat {
private:
    Joueur& joueur;
    Monstre& monstre;
    vector<Bestiaire>& bestiaire;
    vector<ActionACT> catalogue;
    vector<Item> inventaire;
    mt19937 gen;

    void effectuerFight();
    void effectuerAct();
    void appliquerAction(string idAction, Monstre& cible);
    void effectuerItem();
    void effectuerMercy();
    void TourMonstre();

public:
    Combat(Joueur& j, Monstre& m, vector<Bestiaire>& b, vector<ActionACT> c, vector<Item> i);
    void lancer();
};

#endif
