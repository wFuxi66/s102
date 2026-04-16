#include <vector>

#include "Image.h"
#include "Moteur.h"
#include "Personnage.h"
#include "Tuile.h"
#include "Dictionnaire.h"
#include "Objet.h"
#include "Niveau.h"

using namespace std;

int main(int, char**)  // Version special du main, ne pas modifier
{
	// Initialisation du jeu
	Moteur moteur("Mon super jeu vidéo");

	// TODO: charger images, creer personnages, etc.
	Image fond /*,coffreFerme, coffreOuvert*/, gamerOver, decor;
	Personnage Samy, Sommeil, Permis;

	try {
    	fond = Image(moteur, "assets/fond.png");
    	/*
    	coffreFerme = Image(moteur, "assets/coffre_ferme.png");
    	coffreOuvert = Image(moteur, "assets/coffre_ouvert.png");
    	*/
    	gamerOver = Image(moteur, "assets/gameover.png");
    	decor = Image(moteur, "assets/objets.png");

    	Samy = Personnage(moteur, "assets/personnages.png"); // Perso
    	Sommeil = Personnage(moteur, "assets/personnages.png"); // IA
    	Permis = Personnage(moteur, "assets/personnages.png", DROITE); // IA

		// initialisation des ennenmisr
        for (int i = 0; i < 5; i++) Sommeil.allerDroite();
        for (int i = 0; i < 5; i++) Permis.allerBas();

        // Charger le dictionnaire
        Dictionnaire dictionnaire("assets/dictionnaire.txt");

        // Afficher tout le dictionnaire
        cout << "Contenu du dictionnaire :" << endl;
        dictionnaire.afficher();

        // Test 1 : Recherche d'une tuile existante
        {
            Tuile resultat("", 0, 0, "");
            string nomRecherche = "Puits"; // Nom existant dans le dictionnaire
            if (dictionnaire.recherche(nomRecherche, resultat)) {
                cout << "Test 1 - Tuile trouvee :" << endl;
                resultat.afficher();
            } else {
                cout << "Test 1 - Tuile '" << nomRecherche << "' non trouvee." << endl;
            }
        }

        // Test 2 : Recherche d'une tuile inexistante
        {
            Tuile resultat("", 0, 0, "");
            string nomRecherche = "Le Permis de Samy"; // Nom inexistant dans le dictionnaire
            if (dictionnaire.recherche(nomRecherche, resultat)) {
                cout << "Test 2 - Tuile trouvee :" << endl;
                resultat.afficher();
            } else {
                cout << "Test 2 - Tuile '" << nomRecherche << "' non trouvee." << endl;
            }
        }

	} catch (const runtime_error& e) {
    	cout << "Erreur: impossible de charger l'image suivante : " << e.what() << endl;
	}

	bool quitter = false;

	/*
	bool coffre = false;
	int x = 0, y = 0;
	*/

	// Boucle de jeu, appelee a chaque fois que l'ecran doit etre mis a jour
	// (en general, 60 fois par seconde)
	while (!quitter) {
    	// I. Gestion des evenements
    	Evenement evenement = moteur.evenementRecu();
    	while (evenement != AUCUN) {
        	switch (evenement) {
            	// QUITTER = croix de la fenetre ou Echap
            	case QUITTER_APPUYE:
                	quitter = true;
                	break;
            	// TODO: gerer les autres evenements
            	/*
            	case ESPACE_APPUYE:
                	coffre = !coffre;
                	break;
            	case GAUCHE_APPUYE:
                	x -= 16;
                	break;
            	case DROITE_APPUYE:
                	x += 16;
                	break;
            	case HAUT_APPUYE:
                	y -= 16;
                	break;
            	case BAS_APPUYE:
                	y += 16;
                	break;
                	*/
                case GAUCHE_APPUYE:
                    Samy.allerGauche();
                    Samy.selectionnerRectangle(Samy.ChoixPersoX(), Samy.ChoixPersoY() + 16, 16, 16);
                    break;

                case GAUCHE_RELACHE:
                    Samy.selectionnerRectangle(Samy.ChoixPersoX(), Samy.ChoixPersoY(), 16, 16);
                    break;

                case DROITE_APPUYE:
                    Samy.allerDroite();
                    Samy.selectionnerRectangle(Samy.ChoixPersoX(), Samy.ChoixPersoY() + 32, 16, 16);
                    break;

                case DROITE_RELACHE:
                    Samy.selectionnerRectangle(Samy.ChoixPersoX(), Samy.ChoixPersoY(), 16, 16);
                    break;

                case HAUT_APPUYE:
                    Samy.allerHaut();
                    Samy.selectionnerRectangle(Samy.ChoixPersoX(), Samy.ChoixPersoY() + 48, 16, 16);
                    break;

                case HAUT_RELACHE:
                    Samy.selectionnerRectangle(Samy.ChoixPersoX(), Samy.ChoixPersoY(), 16, 16);
                    break;

                case BAS_APPUYE:
                    Samy.allerBas();
                    break;
            }

        	evenement = moteur.evenementRecu();
    	}

    	// II. Mise à jour de l'état du jeu

        if (Samy.touche(Sommeil) || Samy.touche(Permis)) {
            // Efface l'écran
            moteur.initialiserRendu();

            fond.dessiner(0, 0);
            gamerOver.dessiner(32, 48); // Affiche l'image "Game Over"
            moteur.finaliserRendu();
            moteur.attendre(5);
            quitter = true;
        }


    	// TODO: faire bouger vos personnages, etc.

        if (moteur.animationsAmettreAjour()) {
            Sommeil.avancer();
            Permis.avancer();
        }


    	// III. Generation de l'image à afficher

    	moteur.initialiserRendu();  // efface ce qui avait ete affiche
                                	// precedemment et reinitalise en ecran noir

    	// TODO: afficher vos personnages, objets, etc.
    	fond.dessiner(0, 0);

    	/*
    	if (coffre) {
        	coffreOuvert.dessiner(x, y);
    	} else
        	coffreFerme.dessiner(x, y);
    	*/

    	/*
      	Affiche l'image en se cadencant sur la frequence de
      	rafraichissement de l'ecran (donc va en general mettre le
      	programme en pause jusqu'a ce que l'ecran soit rafraichi). En
      	general, 60 images fois par seconde, mais ca peut dependre du
      	materiel
    	*/

    	Samy.dessiner();
    	Sommeil.selectionnerRectangle(7 * 16, 4 * 16, 16, 16);
    	Sommeil.dessiner();
    	Permis.selectionnerRectangle(1 * 16, 4 * 16, 16, 16);
    	Permis.dessiner();


    	moteur.finaliserRendu();
	}

	return 0;
}


