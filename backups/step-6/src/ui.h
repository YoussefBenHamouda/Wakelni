#ifndef UI_H
#define UI_H

#include "raylib.h"
#include "texte.h"

#define LARGEUR_FENETRE 1280
#define HAUTEUR_FENETRE 720

#define COULEUR_VERT (Color){ 27, 127, 92, 255 }
#define COULEUR_VERT_FONCE (Color){ 20, 97, 70, 255 }
#define COULEUR_VERT_CLAIR (Color){ 216, 243, 229, 255 }
#define COULEUR_TEXTE_VERT (Color){ 15, 81, 50, 255 }
#define COULEUR_FOND (Color){ 246, 247, 244, 255 }
#define COULEUR_CARTE (Color){ 255, 255, 255, 255 }
#define COULEUR_TEXTE (Color){ 30, 36, 33, 255 }
#define COULEUR_TEXTE_GRIS (Color){ 98, 110, 104, 255 }
#define COULEUR_ROUGE (Color){ 217, 56, 58, 255 }
#define COULEUR_ROUGE_CLAIR (Color){ 251, 228, 228, 255 }
#define COULEUR_ORANGE (Color){ 232, 111, 44, 255 }
#define COULEUR_ORANGE_CLAIR (Color){ 252, 232, 220, 255 }

#define ECRAN_CONNEXION 0
#define ECRAN_INSCRIPTION 1
#define ECRAN_STOCK 2
#define ECRAN_REGLAGES 3
#define ECRAN_CATALOGUE 4
#define ECRAN_RESERVATIONS 5

#define CONFIRMATION_OUI 1
#define CONFIRMATION_NON 0
#define CONFIRMATION_ATTENTE -1

#define AUCUN_CHAMP -1
#define AUCUN_CLIC -1
#define CLIC_DECONNEXION -2

typedef struct {
    Font logo;
    Font accroche;
    Font titre;
    Font bouton;
    Font sousTitre;
    Font texte;
    Font titrePanneau;
    Font montant;
    Font petit;
    Font ligne;
} TypePolices;

int chargerPolices(TypePolices *polices);
void dechargerPolices(TypePolices *polices);

void dessinerArrondi(Rectangle r, float rayon, Color couleur);
void dessinerCarte(Rectangle r);
void dessinerTexte(Font police, const char *texte, float x, float y, Color couleur);
void dessinerBouton(Font police, Rectangle r, const char *texte, Color fond, Color couleurTexte);
void dessinerZoneTexte(Font police, Rectangle r, const char *texte, int cache, int actif);
void dessinerTexteDroite(Font police, const char *texte, float xDroite, float y, Color couleur);
void dessinerZoneRecherche(Font police, Rectangle r, const char *texte, const char *indication,
                           int actif);
void dessinerTexteCoupe(Font police, const char *texte, float x, float y, float largeurMax,
                        Color couleur);
float largeurPastille(Font police, const char *texte);
void saisirTexte(char *texte, int espacesPermis);
int boutonClique(Rectangle r);
int choisirChamp(Rectangle zones[], int nbZones, int actif);

void dessinerMenu(TypePolices *polices, const char *elements[], int nbElements, int choisi,
                  const char *nom);
int menuClique(int nbElements);

Color couleurCategorie(int categorie);
const char *texteMontant(int millimes);
int boutonCliqueDansZone(Rectangle r, Rectangle zone);
float defiler(Rectangle zone, float decalage, float hauteurContenu);
void dessinerTitre(TypePolices *polices, const char *titre);
void dessinerConfirmation(TypePolices *polices, const char *question, const char *detail,
                          const char *texteOui);
int gererConfirmation(void);

#endif
