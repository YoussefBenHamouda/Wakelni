#ifndef DONNEES_H
#define DONNEES_H

#include <time.h>
#include "utilisateurs.h"
#include "produits.h"
#include "reservations.h"

typedef struct {
    TypeCelluleUtilisateur *utilisateurs;
    TypeCelluleProduit *produits;
    TypeCelluleReservation *reservations;
    TypeUtilisateur *connecte;
} TypeDonnees;

int prixDuProduit(TypeDonnees *donnees, TypeProduit *p, time_t maintenant);
int mettreAJourExpirations(TypeDonnees *donnees);

#endif
