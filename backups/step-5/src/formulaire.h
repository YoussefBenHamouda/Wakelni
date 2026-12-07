#ifndef FORMULAIRE_H
#define FORMULAIRE_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"

#define NB_CHAMPS_FORMULAIRE 6

#define FORMULAIRE_OUVERT 0
#define FORMULAIRE_FERME 1

typedef struct {
    int idProduit;
    char textes[NB_CHAMPS_FORMULAIRE][TAILLE_TEXTE_MAX + 1];
    const char *erreurs[NB_CHAMPS_FORMULAIRE];
    int categorie;
    int remiseAuto;
    int champActif;
} TypeFormulaire;

void ouvrirFormulaire(TypeFormulaire *f, TypeProduit *p);
int gererFormulaire(TypePolices *polices, TypeFormulaire *f, TypeDonnees *donnees);
void dessinerFormulaire(TypePolices *polices, TypeFormulaire *f);

#endif
