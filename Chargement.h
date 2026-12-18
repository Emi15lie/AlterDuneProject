#pragma once
#ifndef CHARGEMENT_H
#define CHARGEMENT_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include "Item.h"
#include "Monstre.h"
#include "ActionACT.h"

using namespace std;

// Enums utiles pour le reste du projet
enum class ItemType { HEAL };
enum class Category { NORMAL, MINIBOSS, BOSS };
enum class CombatResult { VICTORY_KILL, VICTORY_MERCY, DEFEAT };

class Chargement {
private:
    static string trim(const string& s);

    static vector<string> split(const string& line, char delim);

    static bool parseInt(const string& s, int& out);

public:
    static vector<Item> loadItems(const string& path);

    static vector<Monstre> loadMonsters(const string& path);
};

#endif