#ifndef CONNEXION_H
#define CONNEXION_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"

typedef struct {
    char nomUtilisateur[TAILLE_TEXTE_MAX + 1];
    char motDePasse[TAILLE_TEXTE_MAX + 1];
    int champActif;
    const char *erreurNom;
    const char *erreurMotDePasse;
    Rectangle zoneNom;
    Rectangle zoneMotDePasse;
    Rectangle boutonConnexion;
    Rectangle boutonInscription;
} TypeEcranConnexion;

void initialiserEcranConnexion(TypeEcranConnexion *ecran);
int gererEcranConnexion(TypeEcranConnexion *ecran, TypeDonnees *donnees);
void dessinerPresentation(TypePolices *polices);
void dessinerEcranConnexion(TypePolices *polices, TypeEcranConnexion *ecran);

#endif
