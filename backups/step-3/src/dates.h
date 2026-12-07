#ifndef DATES_H
#define DATES_H

#include <time.h>

#define DATE_CORRECTE 0
#define DATE_MAL_ECRITE 1
#define DATE_IMPOSSIBLE 2

int verifierDate(const char *texte, int *jour, int *mois, int *annee);
int verifierHeure(const char *texte, int *heure, int *minute);
time_t creerDate(int jour, int mois, int annee, int heure, int minute);
void ecrireDate(time_t date, char texteDate[], char texteHeure[]);
const char *texteTempsRestant(time_t expiration, time_t maintenant);

#endif
