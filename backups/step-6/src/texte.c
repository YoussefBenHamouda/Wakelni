#include <ctype.h>
#include <string.h>
#include "texte.h"

/* only digits, from 1 to nbChiffresMax of them; returns 1 if correct */
int lireEntier(const char *texte, int nbChiffresMax, int *resultat)
{
    int n = strlen(texte);
    if (n == 0 || n > nbChiffresMax)
        return 0;
    int valeur = 0;
    for (int i = 0; i < n; i++) {
        if (!isdigit((unsigned char)texte[i]))
            return 0;
        valeur = valeur * 10 + (texte[i] - '0');
    }
    *resultat = valeur;
    return 1;
}

/* "2", "2.5" or "2.500" (at most 999.999), result in millimes; returns 1 if correct */
int lirePrix(const char *texte, int *millimes)
{
    char partieEntiere[TAILLE_TEXTE_MAX + 1];
    const char *point = strchr(texte, '.');
    int dinars, decimales = 0;

    if (point == NULL) {
        if (!lireEntier(texte, 3, &dinars))
            return 0;
        *millimes = dinars * 1000;
        return 1;
    }

    int longueur = point - texte;
    strncpy(partieEntiere, texte, longueur);
    partieEntiere[longueur] = '\0';
    if (!lireEntier(partieEntiere, 3, &dinars))
        return 0;

    const char *apres = point + 1;
    int n = strlen(apres);
    if (!lireEntier(apres, 3, &decimales))
        return 0;
    /* "2.5" means 500 millimes, not 5 */
    for (int i = n; i < 3; i++)
        decimales = decimales * 10;

    *millimes = dinars * 1000 + decimales;
    return 1;
}

/* 'A' to 'Z' are followed by 'a' to 'z' 32 places later in the ASCII table */
char minuscule(char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + ('a' - 'A');
    return c;
}

/* is mot somewhere in texte, without looking at upper or lower case? */
int contientSansCasse(const char *texte, const char *mot)
{
    int n = strlen(texte), m = strlen(mot);
    for (int debut = 0; debut + m <= n; debut++) {
        int j = 0;
        while (j < m && minuscule(texte[debut + j]) == minuscule(mot[j]))
            j++;
        if (j == m)
            return 1;
    }
    return 0;
}

int egalSansCasse(const char *a, const char *b)
{
    return strlen(a) == strlen(b) && contientSansCasse(a, b);
}
