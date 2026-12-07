#ifndef PANIER_H
#define PANIER_H

#include "donnees.h"

typedef struct {
    int idProduit;
    int quantite;
} TypeArticle;

typedef struct CelluleArticle {
    TypeArticle donnee;
    struct CelluleArticle *suivant;
} TypeCelluleArticle;

TypeCelluleArticle *insererArticle(TypeCelluleArticle *L, TypeArticle x);
TypeArticle *rechercherArticle(TypeCelluleArticle *L, int idProduit);
TypeCelluleArticle *supprimerArticle(TypeCelluleArticle *L, int idProduit);
void libererPanier(TypeCelluleArticle **pL);

TypeProduit *produitIndisponible(TypeDonnees *donnees, TypeCelluleArticle *panier);
int reserverPanier(TypeDonnees *donnees, TypeCelluleArticle *panier);

#endif
