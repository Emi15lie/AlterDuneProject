#include "Jeu.h"
#include <random>
#include <algorithm>

using namespace std;

Jeu::Jeu(const string& nomDuJoueur) : joueur(nomDuJoueur, 100, 100, 0, 0, 0) {}


void Jeu::initialiser() {
    try {
        inventaire = Chargement::loadItems("items.csv");

        auto catalogue = ActionACT::getCatalogue();

        ActionACT dummy("", "", 0);
        monsterPool = Chargement::loadMonsters("monsters.csv");

        cout << "Donnees chargees avec succes !" << endl;
    }
    catch (const exception& e) {
        cerr << "Erreur lors de l'initialisation : " << e.what() << endl;
    }
}

void Jeu::lancerBouclePrincipale() {
    cout << "Bienvenue Joueur : " << joueur.getNom() << endl;
    while (joueur.getHpActuel() > 0 && joueur.getVictoires() < 10) {       
        cout << "Vous avez : " << joueur.getHpActuel() << " HP" << endl;
        cout << "\n--- Exploration ---" << endl;
        cout << "1. Bestiaire" << endl;
        cout << "2. Demarrer un combat" << endl;
        cout << "3. Statistiques" << endl;
        cout << "4. Items" << endl;
        cout << "5. Quitter" << endl;

        int choix;
        if (!(cin >> choix)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choix == 1) {
            if (bestiaire.empty()) {
                cout << "Le bestiaire est vide pour le moment." << endl;
            }
            else {
                for (const auto& entree : bestiaire) {
                    cout << "Nom : " << entree.getNom() << ", categorie : " << entree.getCategorie() << ", HP Max : " << entree.gethpMax() << ", etat : " << entree.getEtat() << endl;
                }
            }
        }

        else if (choix == 2) {
            demarrerCombat();
        }

        else if (choix == 3) {
            cout << "Joueur: " << joueur.getNom() << endl;
            cout << "HP : " << joueur.getHpActuel() << ", HP max : " << joueur.getHpMax() << endl;
            cout << "Nombres de monstre tues : " << joueur.getMonstresTues()<< endl;
            cout << "Nombres de monstre epargnes : " << joueur.getMonstresEpargnes()<< endl;
            cout << "Victoires: " << joueur.getVictoires() << "/10" << endl;
        }

        else if (choix == 4) {
            afficherInventaire();
        } 

        else if (choix == 5) {
            break;
        }
    }

    if (joueur.getVictoires() >= 10) {
        if (joueur.getMonstresEpargnes() == 0)
        {
            cout << "--- FIN GENOCIDAIRE --- " << endl;
            cout << "Le joueur a tue tous les monstres vaincus" << endl;
        }
        else if (joueur.getMonstresTues() == 0)
        {
            cout << "--- FIN PACIFISTE --- " << endl;
            cout << "Le joueur a epargne tous les monstres vaincus" << endl;
        }
        else
        {
            cout << "--- FIN NEUTRE --- " << endl;
            cout << "Le joueur a a la fois tue et epargne." << endl;
        }

    }
    else if (joueur.getHpActuel() <= 0) {
        cout << "Game Over..." << endl;
    }
}

void Jeu::demarrerCombat() {
    if (monsterPool.empty()) {
        cout << "Aucun monstre a combattre !" << endl;
        return;
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, monsterPool.size() - 1);
    int indexChoisi = dis(gen);
    Monstre& adversaire = monsterPool[indexChoisi];

    Item itemCombat = (!inventaire.empty()) ? inventaire[0] : Item("Rien", "NONE", 0, 0);

    Combat combat(joueur, adversaire, bestiaire, {}, inventaire);
    combat.lancer();
    if (adversaire.getHpActuel() <= 0) {
        monsterPool.erase(monsterPool.begin() + indexChoisi);
    }
}

void Jeu::afficherInventaire() {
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