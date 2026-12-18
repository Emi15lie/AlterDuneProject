#include <iostream>
#include <string>
#include "Jeu.h"

using namespace std;

int main()
{
    string nomSaisi;
    cout << "Choisissez le nom de votre personnage : ";
    getline(cin, nomSaisi);

    Jeu monJeu(nomSaisi);

    monJeu.initialiser();

    monJeu.lancerBouclePrincipale();

    return 0;
}

