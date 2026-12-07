#ifndef CATALOGUE_H
#define CATALOGUE_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "panneaupanier.h"

#define TOUTES_CATEGORIES -1

/* the cards to show, sorted by expiry; each cell points to a product of the main list */
typedef struct CelluleTri {
    TypeProduit *produit;
    struct CelluleTri *suivant;
} TypeCelluleTri;

typedef struct {
    char recherche[TAILLE_TEXTE_MAX + 1];
    char rechercheUtilisee[TAILLE_TEXTE_MAX + 1];
    int rechercheActive;
    int categorie;
    float decalage;
    int aReconstruire;
    TypeCelluleTri *liste;
} TypeEcranCatalogue;

void initialiserEcranCatalogue(TypeEcranCatalogue *ecran);
void libererListeTri(TypeCelluleTri **pL);
void gererEcranCatalogue(TypePolices *polices, TypeEcranCatalogue *ecran,
                         TypePanneauPanier *panneau, TypeDonnees *donnees);
void dessinerEcranCatalogue(TypePolices *polices, TypeEcranCatalogue *ecran,
                            TypeDonnees *donnees);

#endif
