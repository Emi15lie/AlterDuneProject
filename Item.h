#pragma once
#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>

using namespace std;

class Item {
private:
    string nom;
    string type;
    int valeur;
    int quantite;

public:
    Item(string nom, string type, int valeur, int quantite);

    string getNom();
    int getValeur();
    int getQuantite();

    int Utiliser();
    int ReduireQuantite();
};

#endif
