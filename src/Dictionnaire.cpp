#include "Dictionnaire.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

using namespace std;


// Constructeur
Dictionnaire::Dictionnaire(const std::string& nomFichier) {
    ifstream fichier(nomFichier);
    if (!fichier) {
        throw runtime_error("Impossible d'ouvrir le fichier " + nomFichier);
    }

    int nombreTuiles;
    fichier >> nombreTuiles; // Lire le nombre d'éléments
    fichier.ignore();       // Ignorer la fin de ligne

    for (int i = 0; i < nombreTuiles; ++i) {
        string nom, propriete;
        int x, y;

        fichier >> nom >> x >> y;
        fichier.ignore();             // Ignorer l'espace avant la propriété
        getline(fichier, propriete);  // Lire la propriété complète

        _tuiles.emplace_back(nom, x, y, propriete); // Ajouter au vecteur
    }
}

// Affiche toutes les tuiles
void Dictionnaire::afficher() const {
    for (const auto& tuile : _tuiles) {
        tuile.afficher();
    }
}

// Recherche une tuile par nom
bool Dictionnaire::recherche(const std::string& nom, Tuile& resultat) const {
    // Recherche binaire car le fichier est trié
    size_t gauche = 0, droite = _tuiles.size();
    while (gauche < droite) {
        size_t milieu = gauche + (droite - gauche) / 2;
        if (_tuiles[milieu].getNom() == nom) {
            resultat = _tuiles[milieu];
            return true;
        } else if (_tuiles[milieu].getNom() < nom) {
            gauche = milieu + 1;
        } else {
            droite = milieu;
        }
    }
    return false;
}
