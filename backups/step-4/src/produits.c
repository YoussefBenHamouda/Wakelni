#include <stdio.h>
#include <stdlib.h>
#include "produits.h"

#define FICHIER_PRODUITS "data/products.dat"

const char *nomCategorie(int categorie)
{
    switch (categorie) {
    case CATEGORIE_BOULANGERIE: return "Bakery";
    case CATEGORIE_LAITIER: return "Dairy";
    case CATEGORIE_PRIMEURS: return "Produce";
    case CATEGORIE_PLATS: return "Meals";
    default: return "Groceries";
    }
}

TypeCelluleProduit *insererProduit(TypeCelluleProduit *L, TypeProduit x)
{
    TypeCelluleProduit *p, *nouveau = malloc(sizeof(TypeCelluleProduit));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");
        return L;
    }
    nouveau->donnee = x;
    nouveau->suivant = NULL;
    if (L == NULL)
        return nouveau;
    for (p = L; p->suivant != NULL; p = p->suivant) { }
    p->suivant = nouveau;
    return L;
}

TypeProduit *rechercherProduit(TypeCelluleProduit *L, int id)
{
    TypeCelluleProduit *p = L;
    while (p != NULL && p->donnee.id != id)
        p = p->suivant;
    if (p == NULL)
        return NULL;
    return &p->donnee;
}

TypeCelluleProduit *supprimerProduit(TypeCelluleProduit *L, int id)
{
    TypeCelluleProduit *p = L, *prec = NULL;
    while (p != NULL && p->donnee.id != id) {
        prec = p;
        p = p->suivant;
    }
    if (p == NULL)
        return L;
    if (prec == NULL)
        L = p->suivant;
    else
        prec->suivant = p->suivant;
    free(p);
    return L;
}

int nouvelIdProduit(TypeCelluleProduit *L)
{
    int max = 0;
    for (TypeCelluleProduit *p = L; p != NULL; p = p->suivant)
        if (p->donnee.id > max)
            max = p->donnee.id;
    return max + 1;
}

void libererProduits(TypeCelluleProduit **pL)
{
    TypeCelluleProduit *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        free(p);
    }
}

int sauvegarderProduits(TypeCelluleProduit *L)
{
    FILE *f = fopen(FICHIER_PRODUITS, "wb");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire %s\n", FICHIER_PRODUITS);
        return 0;
    }
    for (TypeCelluleProduit *p = L; p != NULL; p = p->suivant)
        fwrite(&p->donnee, sizeof(TypeProduit), 1, f);
    fclose(f);
    return 1;
}

TypeCelluleProduit *chargerProduits(void)
{
    TypeCelluleProduit *L = NULL;
    TypeProduit x;
    FILE *f = fopen(FICHIER_PRODUITS, "rb");
    if (f == NULL)
        return NULL;
    while (fread(&x, sizeof(TypeProduit), 1, f) == 1)
        L = insererProduit(L, x);
    fclose(f);
    return L;
}
