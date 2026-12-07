#include <stdio.h>
#include "raylib.h"
#include "ui.h"
#include "donnees.h"
#include "connexion.h"
#include "inscription.h"
#include "stock.h"
#include "reglages.h"
#include "panneaupanier.h"
#include "catalogue.h"
#include "mesreservations.h"

#define SECONDES_ENTRE_VERIFICATIONS 60

#define NB_ELEMENTS_MENU 2

const char *menuVendeur[NB_ELEMENTS_MENU] = { "My stock", "Discount settings" };
int ecransVendeur[NB_ELEMENTS_MENU] = { ECRAN_STOCK, ECRAN_REGLAGES };
const char *menuAcheteur[NB_ELEMENTS_MENU] = { "Browse", "My reservations" };
int ecransAcheteur[NB_ELEMENTS_MENU] = { ECRAN_CATALOGUE, ECRAN_RESERVATIONS };

typedef struct {
    TypeEcranConnexion connexion;
    TypeEcranInscription inscription;
    TypeEcranStock stock;
    TypeEcranReglages reglages;
    TypeEcranCatalogue catalogue;
    TypePanneauPanier panier;
    TypeEcranReservations reservations;
} TypeEcrans;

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

/* the screen of the logged-in user; returns the screen to show next */
int gererEspace(TypePolices *polices, int ecran, TypeEcrans *e, TypeDonnees *donnees)
{
    int suivant = gererMenuPrincipal(ecran, donnees);
    if (suivant != ecran)
        return suivant;

    if (ecran == ECRAN_STOCK)
        gererEcranStock(polices, &e->stock, donnees);
    else if (ecran == ECRAN_REGLAGES)
        gererEcranReglages(polices, &e->reglages, donnees);
    else if (ecran == ECRAN_CATALOGUE)
        gererEcranCatalogue(polices, &e->catalogue, &e->panier, donnees);
    else
        gererEcranReservations(&e->reservations, donnees);

    if (ecran == ECRAN_CATALOGUE || ecran == ECRAN_RESERVATIONS) {
        if (gererPanneauPanier(&e->panier, donnees)) {
            e->catalogue.aReconstruire = 1;
            return ECRAN_RESERVATIONS;
        }
    }
    return ecran;
}

/* a screen always opens in its first state, without the old form or question */
void ouvrirEcran(int ecran, TypeEcrans *e, TypeDonnees *donnees)
{
    if (ecran == ECRAN_STOCK)
        initialiserEcranStock(&e->stock);
    else if (ecran == ECRAN_REGLAGES)
        initialiserEcranReglages(&e->reglages, &donnees->connecte->remises);
    else if (ecran == ECRAN_CATALOGUE)
        e->catalogue.aReconstruire = 1;
    else if (ecran == ECRAN_RESERVATIONS)
        initialiserEcranReservations(&e->reservations);
}

/* at logout the cart is emptied and Browse starts again from zero */
void fermerSession(TypeEcrans *e)
{
    viderPanneauPanier(&e->panier);
    libererListeTri(&e->catalogue.liste);
    initialiserEcranCatalogue(&e->catalogue);
}

void dessinerEspace(TypePolices *polices, int ecran, TypeEcrans *e, TypeDonnees *donnees)
{
    dessinerMenuPrincipal(polices, ecran, donnees);
    if (ecran == ECRAN_STOCK)
        dessinerEcranStock(polices, &e->stock, donnees);
    else if (ecran == ECRAN_REGLAGES)
        dessinerEcranReglages(polices, &e->reglages);
    else if (ecran == ECRAN_CATALOGUE)
        dessinerEcranCatalogue(polices, &e->catalogue, donnees);
    else
        dessinerEcranReservations(polices, &e->reservations, donnees);

    if (ecran == ECRAN_CATALOGUE || ecran == ECRAN_RESERVATIONS)
        dessinerPanneauPanier(polices, &e->panier, donnees);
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
    donnees.reservations = chargerReservations();
    donnees.connecte = NULL;
    mettreAJourExpirations(&donnees);
    double derniereVerification = GetTime();

    TypeEcrans e;
    initialiserEcranConnexion(&e.connexion);
    initialiserEcranInscription(&e.inscription);
    initialiserEcranStock(&e.stock);
    initialiserEcranCatalogue(&e.catalogue);
    initialiserPanneauPanier(&e.panier);
    initialiserEcranReservations(&e.reservations);
    int ecran = ECRAN_CONNEXION;

    while (!WindowShouldClose()) {
        int suivant;
        if (ecran == ECRAN_CONNEXION)
            suivant = gererEcranConnexion(&e.connexion, &donnees);
        else if (ecran == ECRAN_INSCRIPTION)
            suivant = gererEcranInscription(&polices, &e.inscription, &donnees);
        else
            suivant = gererEspace(&polices, ecran, &e, &donnees);

        /* reservations expire at startup, at login and every minute */
        int vientDeSeConnecter = (ecran == ECRAN_CONNEXION || ecran == ECRAN_INSCRIPTION)
                        && donnees.connecte != NULL;
        if (vientDeSeConnecter || GetTime() - derniereVerification >= SECONDES_ENTRE_VERIFICATIONS) {
            if (mettreAJourExpirations(&donnees))
                e.catalogue.aReconstruire = 1;
            derniereVerification = GetTime();
        }

        if (suivant != ecran) {
            if (suivant == ECRAN_CONNEXION && ecran != ECRAN_INSCRIPTION)
                fermerSession(&e);
            ouvrirEcran(suivant, &e, &donnees);
            ecran = suivant;
        }

        BeginDrawing();
        ClearBackground(COULEUR_FOND);
        if (ecran == ECRAN_CONNEXION)
            dessinerEcranConnexion(&polices, &e.connexion);
        else if (ecran == ECRAN_INSCRIPTION)
            dessinerEcranInscription(&polices, &e.inscription);
        else
            dessinerEspace(&polices, ecran, &e, &donnees);
        EndDrawing();
    }

    fermerSession(&e);
    libererUtilisateurs(&donnees.utilisateurs);
    libererProduits(&donnees.produits);
    libererReservations(&donnees.reservations);
    dechargerPolices(&polices);
    CloseWindow();
    return 0;
}
