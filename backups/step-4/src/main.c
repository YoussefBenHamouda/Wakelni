#include <stdio.h>
#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "connexion.h"
#include "inscription.h"
#include "stock.h"
#include "reglages.h"

#define NB_ELEMENTS_MENU 2

const char *menuVendeur[NB_ELEMENTS_MENU] = { "My stock", "Discount settings" };
int ecransVendeur[NB_ELEMENTS_MENU] = { ECRAN_STOCK, ECRAN_REGLAGES };
const char *menuAcheteur[NB_ELEMENTS_MENU] = { "Browse", "My reservations" };
int ecransAcheteur[NB_ELEMENTS_MENU] = { ECRAN_CATALOGUE, ECRAN_RESERVATIONS };

int gererMenuPrincipal(int ecran, TypeDonnees *donnees)
{
    int clic = menuClique(NB_ELEMENTS_MENU);
    if (clic == CLIC_DECONNEXION) {
        donnees->connecte = NULL;
        return ECRAN_CONNEXION;
    }
    if (clic == AUCUN_CLIC)
        return ecran;
    if (donnees->connecte->role == ROLE_VENDEUR)
        return ecransVendeur[clic];
    return ecransAcheteur[clic];
}

void dessinerMenuPrincipal(TypePolices *polices, int ecran, TypeDonnees *donnees)
{
    TypeUtilisateur *u = donnees->connecte;
    if (u->role == ROLE_VENDEUR)
        dessinerMenu(polices, menuVendeur, NB_ELEMENTS_MENU, ecran == ECRAN_REGLAGES,
                     u->nomBoutique);
    else
        dessinerMenu(polices, menuAcheteur, NB_ELEMENTS_MENU, ecran == ECRAN_RESERVATIONS,
                     u->nomUtilisateur);
}

int main()
{
    InitWindow(LARGEUR_FENETRE, HAUTEUR_FENETRE, "Wakelni");
    SetTargetFPS(60);

    TypePolices polices;
    if (!chargerPolices(&polices)) {
        CloseWindow();
        return 1;
    }

    MakeDirectory("data");
    TypeDonnees donnees;
    donnees.utilisateurs = chargerUtilisateurs();
    donnees.produits = chargerProduits();
    donnees.connecte = NULL;

    TypeEcranConnexion connexion;
    initialiserEcranConnexion(&connexion);
    TypeEcranInscription inscription;
    initialiserEcranInscription(&inscription);
    TypeEcranStock stock;
    initialiserEcranStock(&stock);
    TypeEcranReglages reglages;
    int ecran = ECRAN_CONNEXION;

    while (!WindowShouldClose()) {
        int suivant = ecran;
        if (ecran == ECRAN_CONNEXION)
            suivant = gererEcranConnexion(&connexion, &donnees);
        else if (ecran == ECRAN_INSCRIPTION)
            suivant = gererEcranInscription(&polices, &inscription, &donnees);
        else {
            suivant = gererMenuPrincipal(ecran, &donnees);
            if (suivant == ecran && ecran == ECRAN_STOCK)
                gererEcranStock(&polices, &stock, &donnees);
            else if (suivant == ecran && ecran == ECRAN_REGLAGES)
                gererEcranReglages(&polices, &reglages, &donnees);
        }
        /* a screen always opens in its first state, without the old form or question */
        if (suivant != ecran && suivant == ECRAN_STOCK)
            initialiserEcranStock(&stock);
        if (suivant != ecran && suivant == ECRAN_REGLAGES)
            initialiserEcranReglages(&reglages, &donnees.connecte->remises);
        ecran = suivant;

        BeginDrawing();
        ClearBackground(COULEUR_FOND);
        if (ecran == ECRAN_CONNEXION)
            dessinerEcranConnexion(&polices, &connexion);
        else if (ecran == ECRAN_INSCRIPTION)
            dessinerEcranInscription(&polices, &inscription);
        else {
            dessinerMenuPrincipal(&polices, ecran, &donnees);
            if (ecran == ECRAN_STOCK)
                dessinerEcranStock(&polices, &stock, &donnees);
            else if (ecran == ECRAN_REGLAGES)
                dessinerEcranReglages(&polices, &reglages);
        }
        EndDrawing();
    }

    libererUtilisateurs(&donnees.utilisateurs);
    libererProduits(&donnees.produits);
    dechargerPolices(&polices);
    CloseWindow();
    return 0;
}
