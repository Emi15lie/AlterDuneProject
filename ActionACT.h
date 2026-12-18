#pragma once
#ifndef ACTIONACT_H
#define ACTIONACT_H

#include <string>
#include <vector>
#include <map>

using namespace std;

class ActionACT {
private:
    string identifiant;
    string texte;
    int impactMercy;

public:
    ActionACT();
    ActionACT(string identifiant, string texte, int impactMercy);
    string getIdentifiant();
    string getTexte();
    int getImpactMercy();

    static map<string, ActionACT> getCatalogue();

    static int calculerNouvelleMercy(int actuel, int impactMercy, int maxMercy = 100);
};

#endif
