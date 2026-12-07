#ifndef STOCK_H
#define STOCK_H

#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "formulaire.h"

#define MODE_LISTE 0
#define MODE_FORMULAIRE 1
#define MODE_SUPPRESSION 2

typedef struct {
    int mode;
    float decalage;
    int idChoisi;
    TypeFormulaire formulaire;
} TypeEcranStock;

void initialiserEcranStock(TypeEcranStock *ecran);
void gererEcranStock(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees);
void dessinerEcranStock(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees);

#endif
