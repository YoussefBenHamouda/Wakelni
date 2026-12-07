#ifndef TEXTE_H
#define TEXTE_H

#define TAILLE_TEXTE_MAX 30

int lireEntier(const char *texte, int nbChiffresMax, int *resultat);
int lirePrix(const char *texte, int *millimes);
char minuscule(char c);
int contientSansCasse(const char *texte, const char *mot);
int egalSansCasse(const char *a, const char *b);

#endif
