#pragma once
#ifndef JOUEUR_H
#define JOUEUR_H

#include <string>

using namespace std;

class Joueur
{
private:
    string nom;
    int hpActuel;
    int hpMax;
    int monstresTues;
    int monstresEpargnes;
    int victoires;

public:
    Joueur(string nom, int hpActuel, int hpMax, int monstresTues, int monstresEpargnes, int victoires);

    string getNom();
    void setNom(string nom);
    int getHpActuel();
    int getHpMax();
    int getVictoires();
    int getMonstresTues();
    int getMonstresEpargnes();
    void setHpActuel(int val);
    void ajouterVictoire();
    void ajouterTue();
    void ajouterEpargne();
    void recevoirDegats(int degats);
    void utiliserItem(int valeur);
};

#endif
