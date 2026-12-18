#pragma once
#ifndef JEU_H
#define JEU_H

#include <iostream>
#include <vector>
#include <string>
#include "Joueur.h"
#include "Monstre.h"
#include "Chargement.h"
#include "Combat.h"
#include "Bestiaire.h"

using namespace std;

class Jeu {
private:
    Joueur joueur;
    vector<Bestiaire> bestiaire;
    vector<Monstre> monsterPool;
    vector<Item> inventaire;

    void demarrerCombat();

public:
    Jeu(const string& nomDuJoueur);

    void initialiser();
    void lancerBouclePrincipale();
    void afficherInventaire();
};

#endif
