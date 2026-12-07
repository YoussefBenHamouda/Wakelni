#ifndef MEMOIRE_H
#define MEMOIRE_H

#include <stddef.h>

/* only for "make memoire": every malloc and free of our files goes through a counter */
void *allouerCompte(size_t taille);
void libererCompte(void *p);

#define malloc(taille) allouerCompte(taille)
#define free(p) libererCompte(p)

#endif
