#include "Joueur.h"

Joueur::Joueur(string nom, int hpActuel, int hpMax, int monstresTues, int monstresEpargnes, int victoires)
{
    this->nom = nom;
    this->hpActuel = hpMax;
    this->hpMax = 100;
    this->monstresTues = 0;
    this->monstresEpargnes = 0;
    this->victoires = 0;
}

string Joueur::getNom()
{
    return nom;
}

void Joueur::setNom(string nom)
{
    this->nom = nom;
}

int Joueur::getHpActuel()
{
    return hpActuel;
}

int Joueur::getHpMax()
{
    return hpMax;
}

int Joueur::getVictoires()
{
    return victoires;
}

int Joueur::getMonstresTues()
{
    return monstresTues;
}
int Joueur::getMonstresEpargnes()
{
    return monstresEpargnes;
}

void Joueur::setHpActuel(int val) {
    this->hpActuel = val;
}

void Joueur::ajouterVictoire()
{
    victoires++;
}

void Joueur::ajouterTue()
{
    monstresTues++;
}

void Joueur::ajouterEpargne()
{
    monstresEpargnes++;
}

void Joueur::recevoirDegats(int degats)
{
    hpActuel = hpActuel - degats;
    if (hpActuel < 0)
    {
        hpActuel = 0;
    }
}

void Joueur::utiliserItem(int valeur)
{
    hpActuel = hpActuel + valeur;
}
