#ifndef DONNEES_H
#define DONNEES_H

#include "utilisateurs.h"
#include "produits.h"

typedef struct {
    TypeCelluleUtilisateur *utilisateurs;
    TypeCelluleProduit *produits;
    TypeUtilisateur *connecte;
} TypeDonnees;

#endif
