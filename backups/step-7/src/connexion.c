#include <string.h>
#include "raylib.h"
#include "ui.h"
#include "connexion.h"

#define CHAMP_NOM 0
#define CHAMP_MOT_DE_PASSE 1
#define NB_CHAMPS 2

void initialiserEcranConnexion(TypeEcranConnexion *ecran)
{
    ecran->nomUtilisateur[0] = '\0';
    ecran->motDePasse[0] = '\0';
    ecran->champActif = AUCUN_CHAMP;
    ecran->erreurNom = NULL;
    ecran->erreurMotDePasse = NULL;
    ecran->zoneNom = (Rectangle){ 792, 265, 336, 48 };
    ecran->zoneMotDePasse = (Rectangle){ 792, 353, 336, 48 };
    ecran->boutonConnexion = (Rectangle){ 792, 421, 336, 40 };
    ecran->boutonInscription = (Rectangle){ 792, 485, 336, 40 };
}

/* returns the screen to show next */
int seConnecter(TypeEcranConnexion *ecran, TypeDonnees *donnees)
{
    ecran->erreurNom = NULL;
    ecran->erreurMotDePasse = NULL;
    if (strlen(ecran->nomUtilisateur) == 0)
        ecran->erreurNom = "Enter your username.";
    if (strlen(ecran->motDePasse) == 0)
        ecran->erreurMotDePasse = "Enter your password.";
    if (ecran->erreurNom != NULL || ecran->erreurMotDePasse != NULL)
        return ECRAN_CONNEXION;

    TypeUtilisateur *u = rechercherParNom(donnees->utilisateurs, ecran->nomUtilisateur);
    if (u == NULL || u->hachage != hacher(ecran->motDePasse)) {
        ecran->erreurMotDePasse = "Wrong username or password.";
        return ECRAN_CONNEXION;
    }

    donnees->connecte = u;
    initialiserEcranConnexion(ecran);
    if (u->role == ROLE_VENDEUR)
        return ECRAN_STOCK;
    return ECRAN_CATALOGUE;
}

int gererEcranConnexion(TypeEcranConnexion *ecran, TypeDonnees *donnees)
{
    Rectangle zones[NB_CHAMPS] = { ecran->zoneNom, ecran->zoneMotDePasse };
    ecran->champActif = choisirChamp(zones, NB_CHAMPS, ecran->champActif);

    if (ecran->champActif == CHAMP_NOM)
        saisirTexte(ecran->nomUtilisateur, 0);
    else if (ecran->champActif == CHAMP_MOT_DE_PASSE)
        saisirTexte(ecran->motDePasse, 1);

    if (boutonClique(ecran->boutonConnexion) || IsKeyPressed(KEY_ENTER))
        return seConnecter(ecran, donnees);
    if (boutonClique(ecran->boutonInscription)) {
        initialiserEcranConnexion(ecran);
        return ECRAN_INSCRIPTION;
    }
    return ECRAN_CONNEXION;
}

void dessinerPresentation(TypePolices *polices)
{
    DrawRectangle(0, 0, LARGEUR_FENETRE / 2, HAUTEUR_FENETRE, COULEUR_VERT_FONCE);
    dessinerTexte(polices->logo, "Wakelni", 64, 240, WHITE);
    dessinerTexte(polices->accroche, "Good food,", 64, 296, WHITE);
    dessinerTexte(polices->accroche, "smaller price.", 64, 356, WHITE);
    dessinerTexte(polices->sousTitre, "Reserve near-expiry food and pick it up at the shop.",
                  64, 454, COULEUR_VERT_CLAIR);
}

void dessinerEcranConnexion(TypePolices *polices, TypeEcranConnexion *ecran)
{
    dessinerPresentation(polices);

    Rectangle carte = { 760, 160, 400, 400 };
    dessinerCarte(carte);
    dessinerTexte(polices->titre, "Welcome back", 792, 186, COULEUR_TEXTE);

    dessinerTexte(polices->texte, "Username", 792, 238, COULEUR_TEXTE_GRIS);
    if (ecran->erreurNom != NULL)
        dessinerTexteDroite(polices->texte, ecran->erreurNom, 1128, 238, COULEUR_ROUGE);
    dessinerZoneTexte(polices->texte, ecran->zoneNom, ecran->nomUtilisateur, 0,
                      ecran->champActif == CHAMP_NOM);

    dessinerTexte(polices->texte, "Password", 792, 326, COULEUR_TEXTE_GRIS);
    if (ecran->erreurMotDePasse != NULL)
        dessinerTexteDroite(polices->texte, ecran->erreurMotDePasse, 1128, 326, COULEUR_ROUGE);
    dessinerZoneTexte(polices->texte, ecran->zoneMotDePasse, ecran->motDePasse, 1,
                      ecran->champActif == CHAMP_MOT_DE_PASSE);

    dessinerBouton(polices->bouton, ecran->boutonConnexion, "Log in", COULEUR_VERT, WHITE);
    dessinerBouton(polices->bouton, ecran->boutonInscription, "Create an account",
                   COULEUR_VERT_CLAIR, COULEUR_TEXTE_VERT);
}
