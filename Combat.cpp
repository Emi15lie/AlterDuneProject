#include "Combat.h"
#include <iostream>
#include <algorithm>

using namespace std;

Combat::Combat(Joueur& j, Monstre& m, vector<Bestiaire>& b, vector<ActionACT> c, vector<Item> i)
    : joueur(j), monstre(m), bestiaire(b), catalogue(c), inventaire(i), gen(random_device{}()) {}

void Combat::lancer() {
    bool encours = true;
    cout << "--- DEBUT DU COMBAT ---" << endl;
    cout << monstre.getNom() << " apparait ! (HP: " << monstre.getHpActuel() << ")" << endl;
    
    while (encours) {
        int choice = 0;
        cout << "La jauge de Mercy : " << monstre.getMercy();
        cout << "\n1 - FIGHT, 2 - ACT, 3 - ITEM, 4 - MERCY : ";
        cin >> choice;

        if (choice == 1) {
            effectuerFight();
        }
        else if (choice == 2) {
            effectuerAct();
        }
        else if (choice == 3) {
            effectuerItem();
        }
        else if (choice == 4) {
            effectuerMercy();
            if (monstre.getMercy() >= monstre.getMercyObjectif()) {
                break;
            }
        }

        if (monstre.getHpActuel() <= 0) {
            cout << "Le " << monstre.getNom() << " est vaincu !" << endl;
            joueur.ajouterVictoire();
            joueur.ajouterTue();
            Bestiaire nouvelleEntree;
            nouvelleEntree.setNom(monstre.getNom());
            nouvelleEntree.setCategorie(monstre.getCategorie());
            nouvelleEntree.setHpMax(monstre.getHpMax());
            nouvelleEntree.setEtat("Tue");

            bestiaire.push_back(nouvelleEntree);
            encours = false;
            break;
        }
        TourMonstre();
        if (joueur.getHpActuel() <= 0) {
            cout << "Le " << monstre.getNom() << " vous a battu !" << endl;
            encours = false;
            break;
        }      
    }
}

void Combat::effectuerFight() {
    uniform_int_distribution<> distr(0, monstre.getHpMax());
    int degats = distr(gen);

    if (degats == 0) {
        cout << "Coup rate ! Le monstre n'a rien senti." << endl;
    }
    else {
        cout << "Vous infligez " << degats << " degats." << endl;
        int nouveauxHP = max(0, monstre.getHpActuel() - degats);
        monstre.setHpActuel(nouveauxHP);
        cout << "HP restants du monstre : " << monstre.getHpActuel() << endl;
    }
}

void Combat::effectuerAct() {

    vector<ActionACT>& actions = monstre.getActionsDisponibles();

    if (actions.empty()) {
        cout << "  Ce monstre n'a aucune action ACT disponible.\n";
        return;
    }

    cout << "\n  Choisir une action ACT :\n";
    for (int i = 0; i < (int)actions.size(); i++) {
        cout << "    [" << (i + 1) << "] "
            << actions[i].getIdentifiant() << "\n";
    }
    cout << "    [0] Annuler\n  > ";

    int choix;
    if (!(cin >> choix)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choix == 0) {
        cout << "  Action annulee.\n";
        return;
    }

    if (choix < 1 || choix >(int)actions.size()) {
        cout << "  Choix invalide.\n";
        return;
    }

    ActionACT& action = actions[choix - 1];

    cout << "\n  ** " << action.getIdentifiant() << " **\n";
    cout << "  " << action.getTexte() << "\n";

    int avant = monstre.getMercy();
    monstre.modifierMercy(action.getImpactMercy());
    int apres = monstre.getMercy();

    int delta = apres - avant;
    if (delta > 0)
        cout << "  -> Mercy +" << delta
        << " (" << apres << "/" << monstre.getMercyObjectif() << ")\n";
    else if (delta < 0)
        cout << "  -> Mercy " << delta
        << " (" << apres << "/" << monstre.getMercyObjectif() << ")\n";
    else
        cout << "  -> Mercy inchange. (" << apres << "/" << monstre.getMercyObjectif() << ")\n";

    if (monstre.getMercy() >= monstre.getMercyObjectif())
        cout << "  >> " << monstre.getNom()
        << " semble pret a etre epargne ! (MERCY disponible)\n";
}

void Combat::appliquerAction(string idAction, Monstre& cible) {
    map<string, ActionACT> catalogue = ActionACT::getCatalogue();

    if (catalogue.find(idAction) != catalogue.end()) {
        ActionACT action = catalogue[idAction];

        cout << "\n> " << action.getTexte() << endl;

        int nouvelleMercy = ActionACT::calculerNouvelleMercy(cible.getMercy(), action.getImpactMercy(), cible.getMercyObjectif());

        if (nouvelleMercy > cible.getMercyObjectif()) nouvelleMercy = cible.getMercyObjectif();
        if (nouvelleMercy < 0) nouvelleMercy = 0;

        cible.setMercy(nouvelleMercy);

        cout << "Mercy de " << cible.getNom() << " : "
            << cible.getMercy() << "/" << cible.getMercyObjectif() << endl;
    }
}

void Combat::effectuerItem() {
    cout << "\n--- INVENTAIRE ---" << endl;

    if (inventaire.empty()) {
        cout << "Votre inventaire est vide." << endl;
        return;
    }

    for (size_t i = 0; i < inventaire.size(); ++i) {
        cout << i + 1 << ". " << inventaire[i].getNom() << endl;
        cout << "Quantite: " << inventaire[i].getQuantite() << ", soigne " << inventaire[i].getValeur() << " HP" << endl;
    }
    cout << "Choisissez un objet a utiliser : ";

    int choix;
    if (!(cin >> choix)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choix == 0) return;

    int index = choix - 1;
    if (index >= 0 && index < (int)inventaire.size()) {
        int soin = inventaire[index].Utiliser();
        if (soin > 0)
            joueur.utiliserItem(soin);
    }
}

void Combat::effectuerMercy() {
    if (monstre.getMercy() >= monstre.getMercyObjectif()) {
        cout << "Le monstre est epargne." << endl;
        joueur.ajouterVictoire();
        joueur.ajouterEpargne();
        Bestiaire nouvelleEntree;
        nouvelleEntree.setNom(monstre.getNom());
        nouvelleEntree.setCategorie(monstre.getCategorie());
        nouvelleEntree.setHpMax(monstre.getHpMax());
        nouvelleEntree.setEtat("Epargne");

        bestiaire.push_back(nouvelleEntree);
    }
    else
    {
        cout << "Vous n'avez pas assez de Mercy" << endl;
    }
}

void Combat::TourMonstre() {
    if (joueur.getHpActuel() == 0) {
        cout << "Fin de jeu " << endl;
    }
    else {
        uniform_int_distribution<> distr(0, joueur.getHpMax());
        int degats = distr(gen);

        if (degats == 0) {
            cout << "Coup rate ! Vous n'avez rien senti." << endl;
        }
        else {
            cout << "Coup critique ! Vous recevez " << degats << " degats." << endl;
            int nouveauxHP = max(0, joueur.getHpActuel() - degats);
            joueur.setHpActuel(nouveauxHP);
            cout << "HP restants du joueur : " << joueur.getHpActuel() << endl;
        }
    }
};
