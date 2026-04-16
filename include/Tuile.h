#ifndef TUILE_H
#define TUILE_H

#include <string>
#include <memory>

#include "Moteur.h"

using namespace std;

class Tuile
{
    string _nom;
    int _x;
    int _y;
    string _propriete;
public:
    // Constructeur
    Tuile(const string& nom, int x, int y, const string& propriete);

    // Accesseurs pour les attributs
    string getNom() const { return _nom; }
    int getX() const { return _x; }
    int getY() const { return _y; }
    string getPropriete() const { return _propriete; }

    // Methodes
    void afficher() const;
};

#endif // TUILE_H
