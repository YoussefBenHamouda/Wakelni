#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "panier.h"

TypeCelluleArticle *insererArticle(TypeCelluleArticle *L, TypeArticle x)
{
    TypeCelluleArticle *p, *nouveau = malloc(sizeof(TypeCelluleArticle));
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

TypeArticle *rechercherArticle(TypeCelluleArticle *L, int idProduit)
{
    TypeCelluleArticle *p = L;
    while (p != NULL && p->donnee.idProduit != idProduit)
        p = p->suivant;
    if (p == NULL)
        return NULL;
    return &p->donnee;
}

TypeCelluleArticle *supprimerArticle(TypeCelluleArticle *L, int idProduit)
{
    TypeCelluleArticle *p = L, *prec = NULL;
    while (p != NULL && p->donnee.idProduit != idProduit) {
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

void libererPanier(TypeCelluleArticle **pL)
{
    TypeCelluleArticle *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        free(p);
    }
}

/* the first cart line that can no longer be reserved (deleted, expired or not enough left),
   or NULL if all are fine; a deleted product gives NULL too, so it is checked by the caller */
TypeProduit *produitIndisponible(TypeDonnees *donnees, TypeCelluleArticle *panier)
{
    time_t maintenant = time(NULL);
    for (TypeCelluleArticle *a = panier; a != NULL; a = a->suivant) {
        TypeProduit *p = rechercherProduit(donnees->produits, a->donnee.idProduit);
        if (p != NULL && (p->expiration <= maintenant || a->donnee.quantite > p->quantite))
            return p;
    }
    return NULL;
}

int vendeurDejaTraite(TypeDonnees *donnees, TypeCelluleArticle *panier, TypeCelluleArticle *a,
                      int idVendeur)
{
    for (TypeCelluleArticle *b = panier; b != a; b = b->suivant) {
        TypeProduit *p = rechercherProduit(donnees->produits, b->donnee.idProduit);
        if (p != NULL && p->idVendeur == idVendeur)
            return 1;
    }
    return 0;
}

/* one reservation for one shop: every cart line of that shop */
TypeReservation creerReservation(TypeDonnees *donnees, TypeCelluleArticle *panier, int idVendeur,
                                 int numero, time_t maintenant)
{
    TypeReservation r;
    r.id = nouvelIdReservation(donnees->reservations);
    r.numero = numero;
    r.idAcheteur = donnees->connecte->id;
    r.idVendeur = idVendeur;
    r.statut = STATUT_ACTIVE;
    r.nbLignes = 0;
    r.lignes = NULL;
    r.expiration = 0;

    for (TypeCelluleArticle *a = panier; a != NULL; a = a->suivant) {
        TypeProduit *p = rechercherProduit(donnees->produits, a->donnee.idProduit);
        if (p != NULL && p->idVendeur == idVendeur) {
            TypeLigne ligne;
            ligne.idProduit = p->id;
            strcpy(ligne.nomProduit, p->nom);
            ligne.quantite = a->donnee.quantite;
            ligne.prix = prixDuProduit(donnees, p, maintenant);
            r.lignes = insererLigne(r.lignes, ligne);
            r.nbLignes++;
            p->quantite -= ligne.quantite;
            if (r.expiration == 0 || p->expiration < r.expiration)
                r.expiration = p->expiration;
        }
    }
    return r;
}

/* returns 0 only if no pickup code is free (999 active codes); the caller has already
   checked produitIndisponible */
int reserverPanier(TypeDonnees *donnees, TypeCelluleArticle *panier)
{
    int correct = 1;
    time_t maintenant = time(NULL);
    for (TypeCelluleArticle *a = panier; a != NULL; a = a->suivant) {
        TypeProduit *p = rechercherProduit(donnees->produits, a->donnee.idProduit);
        if (p != NULL && !vendeurDejaTraite(donnees, panier, a, p->idVendeur)) {
            int numero = prochainNumero(donnees->reservations);
            if (numero == 0)
                correct = 0;
            else {
                TypeReservation r = creerReservation(donnees, panier, p->idVendeur, numero,
                                                     maintenant);
                donnees->reservations = insererReservation(donnees->reservations, r);
            }
        }
    }
    sauvegarderProduits(donnees->produits);
    sauvegarderReservations(donnees->reservations);
    return correct;
}
