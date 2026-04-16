#ifndef DICTIONNAIRE_H
#define DICTIONNAIRE_H

#include <vector>
#include <string>
#include <memory>

#include "Moteur.h"
#include "Tuile.h"

using namespace std;

class Dictionnaire {
    vector<Tuile> _tuiles;

public:
    // Constructeur qui lit le fichier et remplit le vecteur
    Dictionnaire(const string& nomFichier);

    // Affiche toutes les tuiles
    void afficher() const;

    // Recherche une tuile par nom
    bool recherche(const string& nom, Tuile& resultat) const; // Question 8: c'est une recherche dichotomique
};

#endif // DICTIONNAIRE_H
