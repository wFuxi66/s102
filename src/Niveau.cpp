// Niveau.cpp
#include "Niveau.h"
#include "Objet.h"
#include "Dictionnaire.h"
#include <fstream>
#include <stdexcept>
#include <iostream>

Niveau::Niveau(const std::string& fichierNiveau, const std::string& fichierImage, const Dictionnaire& dictionnaire, Moteur& moteur) {
    std::ifstream fichier(fichierNiveau);
    if (!fichier.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier de niveau : " + fichierNiveau);
    }

    int nombreObjets;
    fichier >> nombreObjets;

    _nombreBonus = 0;

    for (int i = 0; i < nombreObjets; ++i) {
        std::string nomObjet;
        int x, y;
        fichier >> nomObjet >> x >> y;
        x *= TAILLE_CASE;
        y *= TAILLE_CASE;

        Objet objet(moteur, fichierImage, nomObjet, dictionnaire, x, y);
        if (objet.getPropriete() == "bonus") {
            ++_nombreBonus;
        }
        _objets.push_back(objet);
    }
}

void Niveau::dessiner() const {
    for (const auto& objet : _objets) {
        objet.dessiner();
    }
}

bool Niveau::caseEstLibre(int x, int y) const {
    for (const auto& objet : _objets) {
        if (objet.getPropriete() == "solide" &&
            objet.getNiveauX() == x && objet.getNiveauY() == y) {
            return false;
        }
    }
    return true;
}

bool Niveau::testerBonusEtPrendre(int x, int y) {
    for (auto& objet : _objets) {
        if (objet.getPropriete() == "bonus" &&
            objet.getNiveauX() == x && objet.getNiveauY() == y) {
            --_nombreBonus;
            objet.cacher();
            return true;
        }
    }
    return false;
}

bool Niveau::gagne() const {
    return _nombreBonus == 0;
}
