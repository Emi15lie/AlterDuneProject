#include "Chargement.h"

string Chargement::trim(const string& s) {
    const string ws = " \t\r\n";
    size_t debut = s.find_first_not_of(ws);
    if (debut == string::npos) return "";
    size_t fin = s.find_last_not_of(ws);
    return s.substr(debut, fin - debut + 1);
}

vector<string> Chargement::split(const string& line, char delim) {
    vector<string> tokens;
    stringstream ss(line);
    string token;
    while (getline(ss, token, delim))
        tokens.push_back(trim(token));
    return tokens;
}

bool Chargement::parseInt(const string& s, int& out) {
    if (s.empty()) return false;
    try {
        size_t pos = 0;
        out = stoi(s, &pos);
        return pos == s.size();
    }
    catch (...) {
        return false;
    }
}

vector<Item> Chargement::loadItems(const string& path) {
    ifstream file(path);
    if (!file.is_open())
        throw runtime_error("[ERREUR] Impossible d'ouvrir : " + path);

    vector<Item> items;
    string line;
    int numLigne = 0;

    while (getline(file, line)) {
        ++numLigne;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        vector<string> tokens = split(line, ',');
        if (tokens.size() < 4) continue;

        string nom = tokens[0];
        int valeur = 0, quantite = 0;

        if (parseInt(tokens[2], valeur) && parseInt(tokens[3], quantite)) {
            items.emplace_back(nom, "HEAL", valeur, quantite);
        }
    }
    return items;
}

vector<Monstre> Chargement::loadMonsters(const string& path) {
    map<string, ActionACT> catalogue = ActionACT::getCatalogue();
    
    ifstream file(path);
    if (!file.is_open())
        throw runtime_error("[ERREUR] Impossible d'ouvrir : " + path);

    vector<Monstre> monsters;
    string line;
    int numLigne = 0;

    while (getline(file, line)) {
        ++numLigne;
        line = trim(line);

        if (line.empty() || line[0] == '#') continue;

        if (line.find("nom") != string::npos) continue;

        vector<string> tokens = split(line, ',');

        if (tokens.size() < 10) {
            continue;
        }

        string nom = tokens[0];       
        string catStr = tokens[1];    
        int hp, atk, def, mercyGoal;

        if (parseInt(tokens[2], hp) && parseInt(tokens[3], atk) &&
            parseInt(tokens[4], def) && parseInt(tokens[5], mercyGoal)) 
        {
            int nbActions = 2; 
            if (catStr == "Miniboss") nbActions = 3;
            else if (catStr == "Boss")     nbActions = 4;

            vector<ActionACT> actionsDisponibles;
            bool actionsOk = true;

            for (int i = 0; i < nbActions; ++i) {
                int colonne = 6 + i;
                if (colonne >= (int)tokens.size()) {
                    cerr << "[monsters.csv] Ligne " << numLigne
                        << " ignoree (action " << (i + 1) << " manquante)\n";
                    actionsOk = false;
                    break;
                }
                string id = tokens[colonne];

                if (id == "-" || id.empty()) {
                    cerr << "[monsters.csv] Ligne " << numLigne
                        << " ignoree (action " << (i + 1) << "/" << nbActions
                        << " vaut '-' alors qu'elle est requise pour " << catStr << ")\n";
                    actionsOk = false;
                    break;
                }

                if (catalogue.find(id) == catalogue.end()) {
                    cerr << "[monsters.csv] Ligne " << numLigne
                        << " ignoree (action '" << id << "' inconnue dans le catalogue)\n";
                    actionsOk = false;
                    break;
                }

                actionsDisponibles.push_back(catalogue.at(id));
            }
            if (!actionsOk) continue;
            monsters.emplace_back(nom, catStr, hp, atk, def, mercyGoal, actionsDisponibles);

        }
        
    }

    cout << monsters.size() << " monstres charges avec succes !" << endl;
    return monsters;
}