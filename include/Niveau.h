#ifndef NIVEAU_H
#define NIVEAU_H

#include <vector>
#include <string>
#include "Objet.h"
#include "Image.h"
#include "Moteur.h"

class Niveau {
    std::vector<Objet> _objets; // Vecteur des objets du niveau
    int _nombreBonus;          // Nombre de bonus restants dans le niveau

public:
    Niveau(const std::string& fichierNiveau, const std::string& fichierImage, const Dictionnaire& dictionnaire, Moteur& moteur);

    void dessiner() const; // Méthode pour dessiner tous les objets du niveau

    bool caseEstLibre(int x, int y) const; // Vérifie si une case est libre
    bool testerBonusEtPrendre(int x, int y); // Teste et récupère un bonus si présent

    bool gagne() const; // Vérifie si le niveau est terminé
};

#endif
