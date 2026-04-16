#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <memory>

#include "Moteur.h"

enum Direction { HAUT, DROITE, BAS, GAUCHE };

class Personnage
{
	Moteur* _moteur;

	// Structures internes de la SDL
	std::shared_ptr<SDL_Texture> _texture;
	SDL_Rect _rectangle;
	int _largeur;
	int _hauteur;

	int _PersoX;
	int _PersoY;

	int _ChoixPersoX;
	int _ChoixPersoY;

	Direction _direction;

public:

	Personnage();

	Personnage(Moteur& moteur, const std::string& nomDuFichier, Direction direction = BAS);

	void dessiner () const;

	void allerDroite();
	void allerGauche();
	void allerHaut();
	void allerBas();

	bool bordAtteint (int coordonnee, int limiteInf, int limiteSup);
	void selectionnerRectangle(int x, int y, int largeur, int hauteur);

	int ChoixPersoX() const {return _ChoixPersoX;}
	int ChoixPersoY() const {return _ChoixPersoY;}

    void mettreAJourDirection();

    void avancer();
    bool touche(Personnage &autre);
};

#endif // PERSONNAGE_H


