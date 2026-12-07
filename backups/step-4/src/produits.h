#ifndef PRODUITS_H
#define PRODUITS_H

#include <time.h>
#include "texte.h"

#define CATEGORIE_BOULANGERIE 0
#define CATEGORIE_LAITIER 1
#define CATEGORIE_PRIMEURS 2
#define CATEGORIE_PLATS 3
#define CATEGORIE_EPICERIE 4
#define NB_CATEGORIES 5

/* prices are in millimes: 1.600 TND is stored as 1600 */
typedef struct {
    int id;
    int idVendeur;
    char nom[TAILLE_TEXTE_MAX + 1];
    int categorie;
    int prixOriginal;
    int prixAffiche;
    int quantite;
    time_t expiration;
    int remiseAuto;
} TypeProduit;

typedef struct CelluleProduit {
    TypeProduit donnee;
    struct CelluleProduit *suivant;
} TypeCelluleProduit;

const char *nomCategorie(int categorie);

TypeCelluleProduit *insererProduit(TypeCelluleProduit *L, TypeProduit p);
TypeProduit *rechercherProduit(TypeCelluleProduit *L, int id);
TypeCelluleProduit *supprimerProduit(TypeCelluleProduit *L, int id);
int nouvelIdProduit(TypeCelluleProduit *L);
void libererProduits(TypeCelluleProduit **pL);

int sauvegarderProduits(TypeCelluleProduit *L);
TypeCelluleProduit *chargerProduits(void);

#endif
