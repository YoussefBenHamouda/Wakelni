#include <stdio.h>
#include <stdlib.h>

long nbAllocations = 0;
long nbLiberations = 0;

void afficherBilanMemoire(void)
{
    printf("Memoire : %ld malloc, %ld free, %ld blocs non liberes\n", nbAllocations,
           nbLiberations, nbAllocations - nbLiberations);
}

/* this file is compiled without memoire.h, so malloc and free here are the real ones */
void *allouerCompte(size_t taille)
{
    if (nbAllocations == 0)
        atexit(afficherBilanMemoire);
    void *p = malloc(taille);
    if (p != NULL)
        nbAllocations++;
    return p;
}

void libererCompte(void *p)
{
    if (p != NULL)
        nbLiberations++;
    free(p);
}
