#ifndef INSCRIPTION_H
#define INSCRIPTION_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"

#define NB_CHAMPS_INSCRIPTION 4

typedef struct {
    int role;
    int typeBoutique;
    char textes[NB_CHAMPS_INSCRIPTION][TAILLE_TEXTE_MAX + 1];
    const char *erreurs[NB_CHAMPS_INSCRIPTION];
    int champActif;
} TypeEcranInscription;

void initialiserEcranInscription(TypeEcranInscription *ecran);
int gererEcranInscription(TypePolices *polices, TypeEcranInscription *ecran,
                          TypeDonnees *donnees);
void dessinerEcranInscription(TypePolices *polices, TypeEcranInscription *ecran);

#endif
