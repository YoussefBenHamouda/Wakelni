#ifndef RETRAIT_H
#define RETRAIT_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"

#define RETRAIT_RIEN 0
#define RETRAIT_DEMANDE_ANNULATION 1

typedef struct {
    char code[TAILLE_TEXTE_MAX + 1];
    int champActif;
    int idReservation;
    const char *erreur;
    float decalage;
} TypePanneauRetrait;

void initialiserPanneauRetrait(TypePanneauRetrait *panneau);
int gererPanneauRetrait(TypePanneauRetrait *panneau, TypeDonnees *donnees);
void dessinerPanneauRetrait(TypePolices *polices, TypePanneauRetrait *panneau,
                            TypeDonnees *donnees);

#endif
