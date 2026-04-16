// Objet.cpp
#include "Objet.h"
#include "Dictionnaire.h"
#include <iostream>

Objet::Objet(Moteur& moteur, const std::string& fichierImage, const std::string& nomObjet,
             const Dictionnaire& dictionnaire, int niveauX, int niveauY)
    : _moteur(&moteur), _image(moteur, fichierImage), _niveau_x(niveauX), _niveau_y(niveauY) {

    // Recherche dans le dictionnaire
    Tuile resultat;
    if (dictionnaire.recherche(nomObjet, resultat)) {
        _skin_x = resultat.getX();
        _skin_y = resultat.getY();
        _propriete = resultat.getPropriete();
    } else {
        std::cerr << "Erreur : Objet non trouvé dans le dictionnaire : " << nomObjet << std::endl;
        _skin_x = 0;
        _skin_y = 0;
        _propriete = "inconnu";
    }

    // Sélectionner la bonne partie de la feuille de sprites
    _image.selectionnerRectangle(_skin_x, _skin_y, TAILLE_CASE, TAILLE_CASE);
}

void Objet::dessiner() const {
    _image.dessiner(_niveau_x, _niveau_y);
}

void Objet::cacher() {
    _propriete = "cache";
}
