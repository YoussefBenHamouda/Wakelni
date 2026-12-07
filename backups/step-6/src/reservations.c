#include <stdio.h>
#include <stdlib.h>
#include "raylib.h"
#include "reservations.h"

#define FICHIER_RESERVATIONS "data/reservations.dat"

TypeCelluleLigne *insererLigne(TypeCelluleLigne *L, TypeLigne x)
{
    TypeCelluleLigne *p, *nouveau = malloc(sizeof(TypeCelluleLigne));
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

void libererLignes(TypeCelluleLigne **pL)
{
    TypeCelluleLigne *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        free(p);
    }
}

int totalReservation(TypeReservation *r)
{
    int total = 0;
    for (TypeCelluleLigne *p = r->lignes; p != NULL; p = p->suivant)
        total += p->donnee.prix * p->donnee.quantite;
    return total;
}

/* 7 -> "WK-007" */
const char *texteCode(int numero)
{
    return TextFormat("WK-%03d", numero);
}

TypeCelluleReservation *insererReservation(TypeCelluleReservation *L, TypeReservation x)
{
    TypeCelluleReservation *p, *nouveau = malloc(sizeof(TypeCelluleReservation));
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

int nouvelIdReservation(TypeCelluleReservation *L)
{
    int max = 0;
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant)
        if (p->donnee.id > max)
            max = p->donnee.id;
    return max + 1;
}

int numeroActif(TypeCelluleReservation *L, int numero)
{
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant)
        if (p->donnee.statut == STATUT_ACTIVE && p->donnee.numero == numero)
            return 1;
    return 0;
}

/* the counter goes on from the last code given (999 is followed by 001) and skips the codes
   still active; returns 0 if all 999 codes are active */
int prochainNumero(TypeCelluleReservation *L)
{
    int numero = 0;
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant)
        numero = p->donnee.numero;

    for (int essai = 0; essai < NUMERO_CODE_MAX; essai++) {
        numero = numero % NUMERO_CODE_MAX + 1;
        if (!numeroActif(L, numero))
            return numero;
    }
    return 0;
}

TypeReservation *rechercherReservation(TypeCelluleReservation *L, int id)
{
    TypeCelluleReservation *p = L;
    while (p != NULL && p->donnee.id != id)
        p = p->suivant;
    if (p == NULL)
        return NULL;
    return &p->donnee;
}

/* "wk-7" does not work but "wk-007" does: the code is compared as the buyer sees it */
TypeReservation *rechercherCodeActif(TypeCelluleReservation *L, int idVendeur,
                                     const char *code)
{
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant) {
        TypeReservation *r = &p->donnee;
        if (r->statut == STATUT_ACTIVE && r->idVendeur == idVendeur
            && egalSansCasse(code, texteCode(r->numero)))
            return r;
    }
    return NULL;
}

/* is this product in a reservation that is still active? */
int produitReserve(TypeCelluleReservation *L, int idProduit)
{
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant) {
        if (p->donnee.statut == STATUT_ACTIVE) {
            for (TypeCelluleLigne *q = p->donnee.lignes; q != NULL; q = q->suivant)
                if (q->donnee.idProduit == idProduit)
                    return 1;
        }
    }
    return 0;
}

/* cancelled or expired: the held quantities go back to the stock */
void annulerReservation(TypeReservation *r, int statut, TypeCelluleProduit *produits)
{
    r->statut = statut;
    for (TypeCelluleLigne *q = r->lignes; q != NULL; q = q->suivant) {
        TypeProduit *p = rechercherProduit(produits, q->donnee.idProduit);
        if (p != NULL)
            p->quantite += q->donnee.quantite;
    }
}

/* returns how many reservations have just expired */
int verifierExpirations(TypeCelluleReservation *L, TypeCelluleProduit *produits)
{
    int n = 0;
    time_t maintenant = time(NULL);
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant) {
        if (p->donnee.statut == STATUT_ACTIVE && p->donnee.expiration <= maintenant) {
            annulerReservation(&p->donnee, STATUT_EXPIREE, produits);
            n++;
        }
    }
    return n;
}

void libererReservations(TypeCelluleReservation **pL)
{
    TypeCelluleReservation *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        libererLignes(&p->donnee.lignes);
        free(p);
    }
}

/* each reservation is written, followed by its nbLignes lines */
int sauvegarderReservations(TypeCelluleReservation *L)
{
    FILE *f = fopen(FICHIER_RESERVATIONS, "wb");
    if (f == NULL) {
        printf("Erreur : impossible d'ecrire %s\n", FICHIER_RESERVATIONS);
        return 0;
    }
    for (TypeCelluleReservation *p = L; p != NULL; p = p->suivant) {
        fwrite(&p->donnee, sizeof(TypeReservation), 1, f);
        for (TypeCelluleLigne *q = p->donnee.lignes; q != NULL; q = q->suivant)
            fwrite(&q->donnee, sizeof(TypeLigne), 1, f);
    }
    fclose(f);
    return 1;
}

TypeCelluleReservation *chargerReservations(void)
{
    TypeCelluleReservation *L = NULL;
    TypeReservation r;
    TypeLigne ligne;
    FILE *f = fopen(FICHIER_RESERVATIONS, "rb");
    if (f == NULL)
        return NULL;
    while (fread(&r, sizeof(TypeReservation), 1, f) == 1) {
        /* the pointer read from the file is meaningless: the lines are rebuilt */
        r.lignes = NULL;
        int lues = 0;
        while (lues < r.nbLignes && fread(&ligne, sizeof(TypeLigne), 1, f) == 1) {
            r.lignes = insererLigne(r.lignes, ligne);
            lues++;
        }
        if (lues < r.nbLignes) {
            printf("Erreur : %s est incomplet\n", FICHIER_RESERVATIONS);
            libererLignes(&r.lignes);
            break;
        }
        L = insererReservation(L, r);
    }
    fclose(f);
    return L;
}
