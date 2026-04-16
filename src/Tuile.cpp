#include "Tuile.h"

using namespace std;

Tuile::Tuile(const string& nom, int x, int y, const string& propriete)
    : _nom(nom), _x(x), _y(y), _propriete(propriete) {}

void Tuile::afficher() const {
    cout << "Nom: " << _nom << ", X: " << _x << ", Y: " << _y << ", Propriete: " << _propriete << endl;
}
