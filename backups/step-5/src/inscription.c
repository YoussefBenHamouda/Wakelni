#include <string.h>
#include "raylib.h"
#include "ui.h"
#include "inscription.h"
#include "connexion.h"

#define CHAMP_NOM 0
#define CHAMP_MOT_DE_PASSE 1
#define CHAMP_BOUTIQUE 2
#define CHAMP_QUARTIER 3

#define X_CHAMP 792
#define LARGEUR_CHAMP 336

const char *nomsRoles[2] = { "Buyer", "Seller" };
const char *nomsTypesBoutique[3] = { "Bakery", "Shop", "Supermarket" };
const char *etiquettesInscription[NB_CHAMPS_INSCRIPTION] = {
    "Username", "Password", "Shop name", "Neighborhood"
};

void initialiserEcranInscription(TypeEcranInscription *ecran)
{
    ecran->role = ROLE_ACHETEUR;
    ecran->typeBoutique = BOUTIQUE_BOULANGERIE;
    for (int i = 0; i < NB_CHAMPS_INSCRIPTION; i++) {
        ecran->textes[i][0] = '\0';
        ecran->erreurs[i] = NULL;
    }
    ecran->champActif = AUCUN_CHAMP;
}

/* a buyer only has the first 2 boxes, a seller has 4 */
int nbChampsVisibles(TypeEcranInscription *ecran)
{
    if (ecran->role == ROLE_VENDEUR)
        return 4;
    return 2;
}

/* the card is shorter for a buyer, so everything starts lower to stay centered */
float hautCarte(TypeEcranInscription *ecran)
{
    if (ecran->role == ROLE_VENDEUR)
        return 24;
    return 143;
}

float hauteurCarte(TypeEcranInscription *ecran)
{
    if (ecran->role == ROLE_VENDEUR)
        return 672;
    return 434;
}

Rectangle zoneChampInscription(TypeEcranInscription *ecran, int i)
{
    return (Rectangle){ X_CHAMP, hautCarte(ecran) + 168 + 82 * i, LARGEUR_CHAMP, 48 };
}

/* pills: the roles on line 0, the shop types on line 1 */
Rectangle zonePastille(TypePolices *polices, TypeEcranInscription *ecran, int ligne, int i)
{
    const char **noms = nomsRoles;
    float y = hautCarte(ecran) + 94;
    if (ligne == 1) {
        noms = nomsTypesBoutique;
        y = hautCarte(ecran) + 496;
    }
    float x = X_CHAMP;
    for (int j = 0; j < i; j++)
        x += largeurPastille(polices->bouton, noms[j]) + 8;
    return (Rectangle){ x, y, largeurPastille(polices->bouton, noms[i]), 40 };
}

Rectangle zoneBoutonCreer(TypeEcranInscription *ecran)
{
    return (Rectangle){ X_CHAMP, hautCarte(ecran) + hauteurCarte(ecran) - 116,
                        LARGEUR_CHAMP, 40 };
}

Rectangle zoneBoutonRetour(TypeEcranInscription *ecran)
{
    return (Rectangle){ X_CHAMP, hautCarte(ecran) + hauteurCarte(ecran) - 64,
                        LARGEUR_CHAMP, 40 };
}

int verifierInscription(TypeEcranInscription *ecran, TypeDonnees *donnees)
{
    int correct = 1;
    for (int i = 0; i < NB_CHAMPS_INSCRIPTION; i++) {
        ecran->erreurs[i] = NULL;
        if (i < nbChampsVisibles(ecran) && strlen(ecran->textes[i]) == 0) {
            ecran->erreurs[i] = "Required.";
            correct = 0;
        }
    }
    if (rechercherParNom(donnees->utilisateurs, ecran->textes[CHAMP_NOM]) != NULL) {
        ecran->erreurs[CHAMP_NOM] = "Already taken.";
        correct = 0;
    }
    return correct;
}

int creerCompte(TypeEcranInscription *ecran, TypeDonnees *donnees)
{
    if (!verifierInscription(ecran, donnees))
        return ECRAN_INSCRIPTION;

    TypeUtilisateur u;
    u.id = nouvelIdUtilisateur(donnees->utilisateurs);
    u.role = ecran->role;
    strcpy(u.nomUtilisateur, ecran->textes[CHAMP_NOM]);
    u.hachage = hacher(ecran->textes[CHAMP_MOT_DE_PASSE]);
    remisesParDefaut(&u.remises);
    if (u.role == ROLE_VENDEUR) {
        strcpy(u.nomBoutique, ecran->textes[CHAMP_BOUTIQUE]);
        strcpy(u.quartier, ecran->textes[CHAMP_QUARTIER]);
        u.typeBoutique = ecran->typeBoutique;
    } else {
        u.nomBoutique[0] = '\0';
        u.quartier[0] = '\0';
        u.typeBoutique = 0;
    }

    donnees->utilisateurs = insererUtilisateur(donnees->utilisateurs, u);
    sauvegarderUtilisateurs(donnees->utilisateurs);

    donnees->connecte = rechercherParNom(donnees->utilisateurs, u.nomUtilisateur);
    if (donnees->connecte == NULL)
        return ECRAN_INSCRIPTION;
    initialiserEcranInscription(ecran);
    if (u.role == ROLE_VENDEUR)
        return ECRAN_STOCK;
    return ECRAN_CATALOGUE;
}

int gererEcranInscription(TypePolices *polices, TypeEcranInscription *ecran,
                          TypeDonnees *donnees)
{
    for (int i = 0; i < 2; i++)
        if (boutonClique(zonePastille(polices, ecran, 0, i))) {
            ecran->role = i;
            ecran->champActif = AUCUN_CHAMP;
        }
    if (ecran->role == ROLE_VENDEUR) {
        for (int i = 0; i < 3; i++)
            if (boutonClique(zonePastille(polices, ecran, 1, i)))
                ecran->typeBoutique = i;
    }

    int nb = nbChampsVisibles(ecran);
    Rectangle zones[NB_CHAMPS_INSCRIPTION];
    for (int i = 0; i < nb; i++)
        zones[i] = zoneChampInscription(ecran, i);
    ecran->champActif = choisirChamp(zones, nb, ecran->champActif);
    if (ecran->champActif != AUCUN_CHAMP)
        saisirTexte(ecran->textes[ecran->champActif], ecran->champActif != CHAMP_NOM);

    if (boutonClique(zoneBoutonCreer(ecran)) || IsKeyPressed(KEY_ENTER))
        return creerCompte(ecran, donnees);
    if (boutonClique(zoneBoutonRetour(ecran))) {
        initialiserEcranInscription(ecran);
        return ECRAN_CONNEXION;
    }
    return ECRAN_INSCRIPTION;
}

void dessinerPastilles(TypePolices *polices, TypeEcranInscription *ecran, int ligne,
                       const char *noms[], int nb, int choisi)
{
    for (int i = 0; i < nb; i++) {
        Rectangle r = zonePastille(polices, ecran, ligne, i);
        if (i == choisi)
            dessinerBouton(polices->bouton, r, noms[i], COULEUR_VERT, WHITE);
        else
            dessinerBouton(polices->bouton, r, noms[i], COULEUR_VERT_CLAIR, COULEUR_TEXTE_VERT);
    }
}

void dessinerEcranInscription(TypePolices *polices, TypeEcranInscription *ecran)
{
    dessinerPresentation(polices);

    float haut = hautCarte(ecran);
    dessinerCarte((Rectangle){ 760, haut, 400, hauteurCarte(ecran) });
    dessinerTexte(polices->titre, "Create an account", X_CHAMP, haut + 20, COULEUR_TEXTE);

    dessinerTexte(polices->texte, "Role", X_CHAMP, haut + 72, COULEUR_TEXTE_GRIS);
    dessinerPastilles(polices, ecran, 0, nomsRoles, 2, ecran->role);

    for (int i = 0; i < nbChampsVisibles(ecran); i++) {
        Rectangle r = zoneChampInscription(ecran, i);
        dessinerTexte(polices->texte, etiquettesInscription[i], X_CHAMP, r.y - 27,
                      COULEUR_TEXTE_GRIS);
        if (ecran->erreurs[i] != NULL)
            dessinerTexteDroite(polices->texte, ecran->erreurs[i], X_CHAMP + LARGEUR_CHAMP,
                                r.y - 27, COULEUR_ROUGE);
        dessinerZoneTexte(polices->texte, r, ecran->textes[i], i == CHAMP_MOT_DE_PASSE,
                          ecran->champActif == i);
    }

    if (ecran->role == ROLE_VENDEUR) {
        dessinerTexte(polices->texte, "Shop type", X_CHAMP, haut + 474, COULEUR_TEXTE_GRIS);
        dessinerPastilles(polices, ecran, 1, nomsTypesBoutique, 3, ecran->typeBoutique);
    }

    dessinerBouton(polices->bouton, zoneBoutonCreer(ecran), "Create account", COULEUR_VERT, WHITE);
    dessinerBouton(polices->bouton, zoneBoutonRetour(ecran), "Back to log in",
                   COULEUR_VERT_CLAIR, COULEUR_TEXTE_VERT);
}
