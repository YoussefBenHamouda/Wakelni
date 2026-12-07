#ifndef RESERVATIONS_H
#define RESERVATIONS_H

#include <time.h>
#include "texte.h"
#include "produits.h"

#define STATUT_ACTIVE 0
#define STATUT_RETIREE 1
#define STATUT_ANNULEE 2
#define STATUT_EXPIREE 3

#define NUMERO_CODE_MAX 999

/* a line copies the name and the price, so it still shows after the product is deleted */
typedef struct {
    int idProduit;
    char nomProduit[TAILLE_TEXTE_MAX + 1];
    int quantite;
    int prix;
} TypeLigne;

typedef struct CelluleLigne {
    TypeLigne donnee;
    struct CelluleLigne *suivant;
} TypeCelluleLigne;

typedef struct {
    int id;
    int numero;
    int idAcheteur;
    int idVendeur;
    int statut;
    time_t expiration;
    int nbLignes;
    TypeCelluleLigne *lignes;
} TypeReservation;

typedef struct CelluleReservation {
    TypeReservation donnee;
    struct CelluleReservation *suivant;
} TypeCelluleReservation;

TypeCelluleLigne *insererLigne(TypeCelluleLigne *L, TypeLigne x);
void libererLignes(TypeCelluleLigne **pL);
int totalReservation(TypeReservation *r);
const char *texteCode(int numero);

TypeCelluleReservation *insererReservation(TypeCelluleReservation *L, TypeReservation x);
int nouvelIdReservation(TypeCelluleReservation *L);
int prochainNumero(TypeCelluleReservation *L);
TypeReservation *rechercherReservation(TypeCelluleReservation *L, int id);
TypeReservation *rechercherCodeActif(TypeCelluleReservation *L, int idVendeur,
                                     const char *code);
int produitReserve(TypeCelluleReservation *L, int idProduit);
void annulerReservation(TypeReservation *r, int statut, TypeCelluleProduit *produits);
int verifierExpirations(TypeCelluleReservation *L, TypeCelluleProduit *produits);
void libererReservations(TypeCelluleReservation **pL);

int sauvegarderReservations(TypeCelluleReservation *L);
TypeCelluleReservation *chargerReservations(void);

#endif
