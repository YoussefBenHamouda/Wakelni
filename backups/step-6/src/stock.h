#ifndef STOCK_H
#define STOCK_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "formulaire.h"
#include "retrait.h"

#define MODE_LISTE 0
#define MODE_FORMULAIRE 1
#define MODE_SUPPRESSION 2
#define MODE_ANNULATION 3

typedef struct {
    int mode;
    float decalage;
    int idChoisi;
    int idErreur;
    TypeFormulaire formulaire;
    TypePanneauRetrait retrait;
} TypeEcranStock;

void initialiserEcranStock(TypeEcranStock *ecran);
void gererEcranStock(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees);
void dessinerEcranStock(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees);

#endif
