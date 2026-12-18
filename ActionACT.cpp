#include <string>
#include <vector>
#include <map>
#include "ActionACT.h"

using namespace std;

ActionACT::ActionACT() {
    this->identifiant = "";
    this->texte = "";
    this->impactMercy = 0;
}

ActionACT::ActionACT(string identifiant, string texte, int impactMercy) {
    this->identifiant = identifiant;
    this->texte = texte;
    this->impactMercy = impactMercy;
}

string ActionACT::getIdentifiant() {
    return identifiant;
}

string ActionACT::getTexte() {
    return texte;
}

int ActionACT::getImpactMercy() {
    return impactMercy;
}

map<string, ActionACT> ActionACT::getCatalogue() {
    return {
        {"DISCUTER", {"DISCUTER", "Tu lui poses des questions sur sa vie.", 50}},
        {"RASSURER", {"RASSURER", "Tu lui expliques doucement que tout ira bien.", 70}},
        {"OBSERVER", {"OBSERVER", "Tu l'observes attentivement.", 30}},
        {"CARESSER", {"CARESSER", "Tu tends doucement la main vers le monstre.", 25}},
        {"FLATTER",  {"FLATTER", "Tu lui dis qu'il semble super fort et beau.", 40}},
        {"OFFRIR",   {"OFFRIR", "Tu offres un petit cadeau.", 55}},
        {"INSULTER", {"INSULTER", "Tu lui dis qu'il n'a aucune force.", -25}},
        {"PROVOQUER",{"PROVOQUER", "Tu le nargues", -40}}
    };
}

int ActionACT::calculerNouvelleMercy(int actuel, int impactMercy, int maxMercy) {
    int nouveau = actuel + impactMercy;
    return nouveau;
}


