#include <SDL_image.h>

#include "Personnage.h"

struct Texture_deleter
{
  void operator()(SDL_Texture* t) const
  {
	SDL_DestroyTexture(t);
  }
};

Personnage::Personnage()
{

}

Personnage::Personnage(Moteur& moteur, const std::string& nomDuFichier, Direction direction)
  : _moteur(&moteur), _direction(direction)
{
  SDL_Surface* surface = IMG_Load(nomDuFichier.c_str());
  if (surface == nullptr)
	throw std::runtime_error("Impossible de charger " + nomDuFichier);

  _texture = std::shared_ptr<SDL_Texture>(SDL_CreateTextureFromSurface(_moteur->getRenderer(), surface),
                                      	Texture_deleter());

  selectionnerRectangle(_ChoixPersoX = 7 * 16, _ChoixPersoY = 0 * 16, 16, 16); // changer de skin ici
  SDL_FreeSurface(surface);

  _PersoX = 0;
  _PersoY = 0;

  mettreAJourDirection();
  mettreAJourDirection();

}

void Personnage::dessiner() const
{
  SDL_Rect target;
  target.x = _PersoX * ECHELLE;
  target.y = _PersoY * ECHELLE;
  target.w = _rectangle.w * ECHELLE;
  target.h = _rectangle.h * ECHELLE;
  SDL_RenderCopy(_moteur->getRenderer(), _texture.get(), &_rectangle, &target);
}

void Personnage::allerDroite() {
	if (!bordAtteint(_PersoX, 0, 128)) {
    	_PersoX += 16;
	}
}

void Personnage::allerGauche()
{
	if (!bordAtteint(_PersoX, 16, 144)) {
    	_PersoX -= 16;
	}
}

void Personnage::allerHaut()
{
	if (!bordAtteint(_PersoY, 16, 112)) {
    	_PersoY -= 16;
	}
}

void Personnage::allerBas()
{
	if (!bordAtteint(_PersoY, 0, 96)) {
    	_PersoY += 16;
	}
}

bool Personnage::bordAtteint(int coordonnee, int limiteInf, int limiteSup) {
	return (coordonnee < limiteInf || coordonnee > limiteSup);
}

void Personnage::selectionnerRectangle(int x, int y, int largeur, int hauteur)
{
	_rectangle.x = x;
	_rectangle.y = y;
	_rectangle.w = largeur;
	_rectangle.h = hauteur;
}

void Personnage::mettreAJourDirection() {
    switch (_direction) {
        case BAS:
            selectionnerRectangle(_ChoixPersoX, _ChoixPersoY, 16, 16);
            break;
        case HAUT:
            selectionnerRectangle(_ChoixPersoX, _ChoixPersoY + 48, 16, 16);
            break;
        case DROITE:
            selectionnerRectangle(_ChoixPersoX, _ChoixPersoY + 32, 16, 16);
            break;
        case GAUCHE:
            selectionnerRectangle(_ChoixPersoX, _ChoixPersoY + 16, 16, 16);
            break;
    }
}

void Personnage::avancer() {
    switch (_direction) {
        case DROITE:
            if (!bordAtteint(_PersoX, 0, 128)) {
                _PersoX += 16;
            } else {
                _direction = GAUCHE;
                mettreAJourDirection();
            }
            break;

        case GAUCHE:
            if (!bordAtteint(_PersoX, 16, 144)) {
                _PersoX -= 16;
            } else {
                _direction = DROITE;
                mettreAJourDirection();
            }
            break;

        case BAS:
            if (!bordAtteint(_PersoY, 0, 96)) {
                _PersoY += 16;
            } else {
                _direction = HAUT;
                mettreAJourDirection();
            }
            break;

        case HAUT:
            if (!bordAtteint(_PersoY, 16, 112)) {
                _PersoY -= 16;
            } else {
                _direction = BAS;
                mettreAJourDirection();
            }
            break;
    }
}

bool Personnage::touche(Personnage &autre)
{
    return _PersoX == autre._PersoX && _PersoY == autre._PersoY;
}



