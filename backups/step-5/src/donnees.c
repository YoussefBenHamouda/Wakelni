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
