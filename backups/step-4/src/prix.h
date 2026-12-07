#ifndef PRIX_H
#define PRIX_H

#include <time.h>
#include "produits.h"

#define NB_PALIERS 3

/* step i: from heures[i] hours before expiry, the price drops by pourcentages[i] % */
typedef struct {
    int heures[NB_PALIERS];
    int pourcentages[NB_PALIERS];
} TypeRemises;

void remisesParDefaut(TypeRemises *r);
int prixActuel(TypeProduit *p, TypeRemises *r, time_t maintenant);
int pourcentageReduction(int prixOriginal, int prix);

#endif
