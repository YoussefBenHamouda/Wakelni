#ifndef MESRESERVATIONS_H
#define MESRESERVATIONS_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"

typedef struct {
    float decalage;
    int idChoisi;
} TypeEcranReservations;

void initialiserEcranReservations(TypeEcranReservations *ecran);
void gererEcranReservations(TypeEcranReservations *ecran, TypeDonnees *donnees);
void dessinerEcranReservations(TypePolices *polices, TypeEcranReservations *ecran,
                               TypeDonnees *donnees);

#endif
