#ifndef PANNEAUPANIER_H
#define PANNEAUPANIER_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "panier.h"

typedef struct {
    TypeCelluleArticle *articles;
    float decalage;
    const char *erreur;
    char nomErreur[TAILLE_TEXTE_MAX + 1];
} TypePanneauPanier;

void initialiserPanneauPanier(TypePanneauPanier *panneau);
void viderPanneauPanier(TypePanneauPanier *panneau);
void ajouterAuPanier(TypePanneauPanier *panneau, TypeProduit *p);
int gererPanneauPanier(TypePanneauPanier *panneau, TypeDonnees *donnees);
void dessinerPanneauPanier(TypePolices *polices, TypePanneauPanier *panneau,
                           TypeDonnees *donnees);

#endif
