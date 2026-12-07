#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilisateurs.h"

#define FICHIER_UTILISATEURS "data/users.dat"

/* djb2: h = h * 33 + letter, starting from 5381 */
unsigned long hacher(const char *texte)
{
    unsigned long h = 5381;
    for (int i = 0; texte[i] != '\0'; i++)
        h = h * 33 + (unsigned char)texte[i];
    return h;
}

TypeCelluleUtilisateur *insererUtilisateur(TypeCelluleUtilisateur *L, TypeUtilisateur u)
{
    TypeCelluleUtilisateur *p, *nouveau = malloc(sizeof(TypeCelluleUtilisateur));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");
        return L;
    }
    nouveau->donnee = u;
    nouveau->suivant = NULL;
    if (L == NULL)
        return nouveau;
    for (p = L; p->suivant != NULL; p = p->suivant) { }
    p->suivant = nouveau;
    return L;
}

TypeUtilisateur *rechercherParNom(TypeCelluleUtilisateur *L, const char *nom)
{
    TypeCelluleUtilisateur *p = L;
    while (p != NULL && strcmp(p->donnee.nomUtilisateur, nom) != 0)
        p = p->suivant;
    if (p == NULL)
        return NULL;
    return &p->donnee;
}

TypeUtilisateur *rechercherParId(TypeCelluleUtilisateur *L, int id)
{
    TypeCelluleUtilisateur *p = L;
    while (p != NULL && p->donnee.id != id)
        p = p->suivant;
    if (p == NULL)
        return NULL;
    return &p->donnee;
}

int nouvelIdUtilisateur(TypeCelluleUtilisateur *L)
{
    int max = 0;
    for (TypeCelluleUtilisateur *p = L; p != NULL; p = p->suivant)
        if (p->donnee.id > max)
            max = p->donnee.id;
    return max + 1;
}

void libererUtilisateurs(TypeCelluleUtilisateur **pL)
{
    TypeCelluleUtilisateur *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        free(p);
    }
}

/* only the data is written: the pointer suivant would mean nothing after a restart */
int sauvegarderUtilisateurs(TypeCelluleUtilisateur *L)
{
    FILE *f = fopen(FICHIER_UTILISATEURS, "wb");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire %s\n", FICHIER_UTILISATEURS);
        return 0;
    }
    for (TypeCelluleUtilisateur *p = L; p != NULL; p = p->suivant)
        fwrite(&p->donnee, sizeof(TypeUtilisateur), 1, f);
    fclose(f);
    return 1;
}

TypeCelluleUtilisateur *chargerUtilisateurs(void)
{
    TypeCelluleUtilisateur *L = NULL;
    TypeUtilisateur u;
    FILE *f = fopen(FICHIER_UTILISATEURS, "rb");
    if (f == NULL)
        return NULL;
    while (fread(&u, sizeof(TypeUtilisateur), 1, f) == 1)
        L = insererUtilisateur(L, u);
    fclose(f);
    return L;
}
