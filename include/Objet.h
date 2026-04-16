// Objet.h
#ifndef OBJET_H
#define OBJET_H

#include <string>
#include "Image.h"
#include "Dictionnaire.h"
#include "Moteur.h"

class Objet {
    Moteur* _moteur;
    Image _image;
    int _niveau_x;      // Coordonnée X dans le niveau
    int _niveau_y;      // Coordonnée Y dans le niveau
    int _skin_x;        // Coordonnée X dans la feuille de sprites
    int _skin_y;        // Coordonnée Y dans la feuille de sprites
    std::string _propriete; // Propriété associée à l'objet

public:
    Objet(Moteur& moteur, const std::string& fichierImage, const std::string& nomObjet,
          const Dictionnaire& dictionnaire, int niveauX, int niveauY);

    void dessiner() const; // Dessine l'objet sur l'écran

    int getNiveauX() const { return _niveau_x; }
    int getNiveauY() const { return _niveau_y; }
    std::string getPropriete() const { return _propriete; }
};

#endif
