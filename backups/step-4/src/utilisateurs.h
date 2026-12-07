#ifndef UTILISATEURS_H
#define UTILISATEURS_H

#include "texte.h"
#include "prix.h"

#define ROLE_ACHETEUR 0
#define ROLE_VENDEUR 1

#define BOUTIQUE_BOULANGERIE 0
#define BOUTIQUE_EPICERIE 1
#define BOUTIQUE_SUPERMARCHE 2

typedef struct {
    int id;
    int role;
    char nomUtilisateur[TAILLE_TEXTE_MAX + 1];
    unsigned long hachage;
    char nomBoutique[TAILLE_TEXTE_MAX + 1];
    char quartier[TAILLE_TEXTE_MAX + 1];
    int typeBoutique;
    TypeRemises remises;
} TypeUtilisateur;

typedef struct CelluleUtilisateur {
    TypeUtilisateur donnee;
    struct CelluleUtilisateur *suivant;
} TypeCelluleUtilisateur;

unsigned long hacher(const char *texte);

TypeCelluleUtilisateur *insererUtilisateur(TypeCelluleUtilisateur *L, TypeUtilisateur u);
TypeUtilisateur *rechercherParNom(TypeCelluleUtilisateur *L, const char *nom);
TypeUtilisateur *rechercherParId(TypeCelluleUtilisateur *L, int id);
int nouvelIdUtilisateur(TypeCelluleUtilisateur *L);
void libererUtilisateurs(TypeCelluleUtilisateur **pL);

int sauvegarderUtilisateurs(TypeCelluleUtilisateur *L);
TypeCelluleUtilisateur *chargerUtilisateurs(void);

#endif
