#include "Item.h"

Item::Item(string nom, string type, int valeur, int quantite) {
    this->nom = nom;
    this->type = type;
    this->valeur = valeur;
    this->quantite = quantite;
}

string Item::getNom() {
    return nom;
}

int Item::getValeur() {
    return valeur;
}

int Item::getQuantite() {
    return quantite;
}

int Item::Utiliser() {
    if (quantite > 0) {
        cout << "Utilisation de : " << nom << " (" << valeur << " HP)" << endl;
        ReduireQuantite();
        return valeur;
    }
    cout << "Plus de " << nom << endl;
    return 0;
}

int Item::ReduireQuantite() {
    if (quantite > 0) {
        quantite--;
    }
    return quantite;
}

