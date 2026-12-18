#include "Bestiaire.h"
using namespace std;

Bestiaire::Bestiaire(string nom, string categorie, int hpMax, int attaque, int defense, string etat) {
    this->nom = nom;
    this->categorie = categorie;
    this->hpMax = hpMax;
    this->attaque = attaque;
    this->defense = defense;
    this->etat = etat;
}


string Bestiaire::getNom() const {
    return nom;
}
string Bestiaire::getCategorie() const{
    return categorie;
}
int Bestiaire::gethpMax() const{
    return hpMax;
}
int Bestiaire::getAttaque(){
    return attaque;
}
int Bestiaire::getDefense() {
    return defense;
}
string Bestiaire::getEtat() const{
    return etat;
}



void Bestiaire::setNom(string nouveaunom)
{
    this->nom = nouveaunom;
}
void Bestiaire::setCategorie(string nouvellecategorie)
{
    this->categorie = nouvellecategorie;
}
void Bestiaire::setEtat(string nouveletat)
{
    this->etat = nouveletat;
}
void Bestiaire::setHpMax(int nouveauhp)
{
    this->hpMax = nouveauhp;
}

