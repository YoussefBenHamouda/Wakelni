#ifndef REGLAGES_H
#define REGLAGES_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"

#define NB_CHAMPS_REGLAGES 6

typedef struct {
    char textes[NB_CHAMPS_REGLAGES][TAILLE_TEXTE_MAX + 1];
    const char *erreurs[NB_CHAMPS_REGLAGES];
    int champActif;
} TypeEcranReglages;

void initialiserEcranReglages(TypeEcranReglages *ecran, TypeRemises *remises);
void gererEcranReglages(TypePolices *polices, TypeEcranReglages *ecran, TypeDonnees *donnees);
void dessinerEcranReglages(TypePolices *polices, TypeEcranReglages *ecran);

#endif
