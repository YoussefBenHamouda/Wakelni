#include <time.h>
#include "prix.h"

void remisesParDefaut(TypeRemises *r)
{
    r->heures[0] = 24;
    r->pourcentages[0] = 30;
    r->heures[1] = 6;
    r->pourcentages[1] = 60;
    r->heures[2] = 2;
    r->pourcentages[2] = 100;
}

/* hours go down from step 0 to step 2, so the smallest limit is tried first */
int prixActuel(TypeProduit *p, TypeRemises *r, time_t maintenant)
{
    if (!p->remiseAuto)
        return p->prixAffiche;
    time_t secondes = p->expiration - maintenant;
    for (int i = NB_PALIERS - 1; i >= 0; i--)
        if ((time_t)r->heures[i] * 3600 >= secondes)
            return p->prixAffiche * (100 - r->pourcentages[i]) / 100;
    return p->prixAffiche;
}

/* total reduction from the original price, rounded to the nearest whole percent */
int pourcentageReduction(int prixOriginal, int prix)
{
    if (prixOriginal == 0)
        return 0;
    return ((prixOriginal - prix) * 200 + prixOriginal) / (2 * prixOriginal);
}
