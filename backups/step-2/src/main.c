#include <stdio.h>
#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "connexion.h"
#include "inscription.h"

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
    donnees.connecte = NULL;

    TypeEcranConnexion connexion;
    initialiserEcranConnexion(&connexion);
    TypeEcranInscription inscription;
    initialiserEcranInscription(&inscription);
    int ecran = ECRAN_CONNEXION;

    while (!WindowShouldClose()) {
        if (ecran == ECRAN_CONNEXION)
            ecran = gererEcranConnexion(&connexion, &donnees);
        else if (ecran == ECRAN_INSCRIPTION)
            ecran = gererEcranInscription(&polices, &inscription, &donnees);
        else
            ecran = gererMenuPrincipal(ecran, &donnees);

        BeginDrawing();
        ClearBackground(COULEUR_FOND);
        if (ecran == ECRAN_CONNEXION)
            dessinerEcranConnexion(&polices, &connexion);
        else if (ecran == ECRAN_INSCRIPTION)
            dessinerEcranInscription(&polices, &inscription);
        else
            dessinerMenuPrincipal(&polices, ecran, &donnees);
        EndDrawing();
    }

    libererUtilisateurs(&donnees.utilisateurs);
    dechargerPolices(&polices);
    CloseWindow();
    return 0;
}
