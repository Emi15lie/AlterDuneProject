#include "Monstre.h"

Monstre::Monstre(string nom, string categorie, int hpMax, int attaque, int defense, int mercyObjectif, vector<ActionACT> actionsDisponibles) {
    this->nom = nom;
    this->categorie = categorie;
    this->hpMax = hpMax;
    this->hpActuel = hpMax;
    this->attaque = attaque;
    this->defense = defense;
    this->mercy = 0;
    this->mercyObjectif = mercyObjectif;
    this->actionsDisponibles = actionsDisponibles;
}

int Monstre::getHpMax() {
    return hpMax;
}

int Monstre::getMercy() {
    return mercy;
}

int Monstre::getMercyObjectif() {
    return mercyObjectif;
}

void Monstre::setMercy(int nouvellemercy)
{
    this->mercy = nouvellemercy;
}

int Monstre::getHpActuel() {
    return hpActuel;
}

string Monstre::getNom() {
    return nom;
}
string Monstre::getCategorie() {
    return categorie;
}

int Monstre::setHpActuel(int hp) {
    this->hpActuel = hp;
    return this->hpActuel;
}

string Monstre::getCategory() {
    return categorie;
}

int Monstre::getAttaque() {
    return attaque;
}

int Monstre::getDefense() {
    return defense;
}

vector<ActionACT>& Monstre::getActionsDisponibles() {
    return actionsDisponibles;
}

bool Monstre::estVivant() {
    return hpActuel > 0;
}

void Monstre::modifierMercy(int valeur) {
    mercy += valeur;
    if (mercy < 0) {
        mercy = 0;
    }
    if (mercy > mercyObjectif) {
        mercy = mercyObjectif;
    }
}

void Monstre::recevoirDegats(int degats) {
    int degatsSubis = degats - defense;
    if (degatsSubis < 0) {
        degatsSubis = 0;
    }
    hpActuel = hpActuel - degatsSubis;
    if (hpActuel < 0) {
        hpActuel = 0;
    }
}