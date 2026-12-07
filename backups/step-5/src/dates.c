#include <ctype.h>
#include <string.h>
#include <time.h>
#include "raylib.h"
#include "dates.h"

/* value of the nb digits starting at position debut, or -1 if one is not a digit */
int lireChiffres(const char *texte, int debut, int nb)
{
    int valeur = 0;
    for (int i = debut; i < debut + nb; i++) {
        if (!isdigit((unsigned char)texte[i]))
            return -1;
        valeur = valeur * 10 + (texte[i] - '0');
    }
    return valeur;
}

int estBissextile(int annee)
{
    return (annee % 4 == 0 && annee % 100 != 0) || annee % 400 == 0;
}

int joursDansMois(int mois, int annee)
{
    switch (mois) {
    case 2:
        if (estBissextile(annee))
            return 29;
        return 28;
    case 4: case 6: case 9: case 11:
        return 30;
    default:
        return 31;
    }
}

/* "DD/MM/YYYY" */
int verifierDate(const char *texte, int *jour, int *mois, int *annee)
{
    if (strlen(texte) != 10 || texte[2] != '/' || texte[5] != '/')
        return DATE_MAL_ECRITE;
    *jour = lireChiffres(texte, 0, 2);
    *mois = lireChiffres(texte, 3, 2);
    *annee = lireChiffres(texte, 6, 4);
    if (*jour < 0 || *mois < 0 || *annee < 0)
        return DATE_MAL_ECRITE;
    if (*mois < 1 || *mois > 12 || *annee < 1970)
        return DATE_IMPOSSIBLE;
    if (*jour < 1 || *jour > joursDansMois(*mois, *annee))
        return DATE_IMPOSSIBLE;
    return DATE_CORRECTE;
}

/* "HH:MM" */
int verifierHeure(const char *texte, int *heure, int *minute)
{
    if (strlen(texte) != 5 || texte[2] != ':')
        return DATE_MAL_ECRITE;
    *heure = lireChiffres(texte, 0, 2);
    *minute = lireChiffres(texte, 3, 2);
    if (*heure < 0 || *minute < 0)
        return DATE_MAL_ECRITE;
    if (*heure > 23 || *minute > 59)
        return DATE_IMPOSSIBLE;
    return DATE_CORRECTE;
}

/* returns -1 if the computer cannot handle this date (too far away) */
time_t creerDate(int jour, int mois, int annee, int heure, int minute)
{
    struct tm t;
    t.tm_mday = jour;
    t.tm_mon = mois - 1;
    t.tm_year = annee - 1900;
    t.tm_hour = heure;
    t.tm_min = minute;
    t.tm_sec = 0;
    t.tm_isdst = -1;
    return mktime(&t);
}

void ecrireDate(time_t date, char texteDate[], char texteHeure[])
{
    struct tm *t = localtime(&date);
    strcpy(texteDate, TextFormat("%02d/%02d/%04d", t->tm_mday, t->tm_mon + 1, t->tm_year + 1900));
    strcpy(texteHeure, TextFormat("%02d:%02d", t->tm_hour, t->tm_min));
}

const char *texteTempsRestant(time_t expiration, time_t maintenant)
{
    time_t secondes = expiration - maintenant;
    if (secondes <= 0)
        return "Expired";
    if (secondes < 3600)
        return TextFormat("%d min left", (int)(secondes / 60));
    return TextFormat("%d h left", (int)(secondes / 3600));
}
