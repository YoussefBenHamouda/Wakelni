#include <time.h>
#include "donnees.h"

/* the current price depends on the discount steps of the product's seller */
int prixDuProduit(TypeDonnees *donnees, TypeProduit *p, time_t maintenant)
{
    TypeUtilisateur *vendeur = rechercherParId(donnees->utilisateurs, p->idVendeur);
    if (vendeur == NULL)
        return p->prixAffiche;
    return prixActuel(p, &vendeur->remises, maintenant);
}

/* returns 1 if a reservation has just expired (the files are then saved) */
int mettreAJourExpirations(TypeDonnees *donnees)
{
    if (verifierExpirations(donnees->reservations, donnees->produits) == 0)
        return 0;
    sauvegarderProduits(donnees->produits);
    sauvegarderReservations(donnees->reservations);
    return 1;
}
