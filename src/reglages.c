#include <string.h>
#include "raylib.h"
#include "ui.h"
#include "reglages.h"

/* box 2*i holds the hours of step i, box 2*i+1 its percent */
const char *nomsPaliers[NB_PALIERS] = { "First drop", "Second drop", "Last chance" };

void initialiserEcranReglages(TypeEcranReglages *ecran, TypeRemises *remises)
{
    for (int i = 0; i < NB_PALIERS; i++) {
        strcpy(ecran->textes[2 * i], TextFormat("%d", remises->heures[i]));
        strcpy(ecran->textes[2 * i + 1], TextFormat("%d", remises->pourcentages[i]));
    }
    for (int i = 0; i < NB_CHAMPS_REGLAGES; i++)
        ecran->erreurs[i] = NULL;
    ecran->champActif = AUCUN_CHAMP;
}

float xCartePalier(int i)
{
    return 244 + i * 342;
}

Rectangle zoneChampReglages(int champ)
{
    float y = 213;
    if (champ % 2 == 1)
        y = 301;
    return (Rectangle){ xCartePalier(champ / 2) + 24, y, 273, 48 };
}

Rectangle zoneEnregistrerReglages(TypePolices *polices)
{
    return (Rectangle){ 244, 400, largeurPastille(polices->bouton, "Save") + 16, 40 };
}

Rectangle zoneDefaut(TypePolices *polices)
{
    Rectangle enregistrer = zoneEnregistrerReglages(polices);
    return (Rectangle){ enregistrer.x + enregistrer.width + 16, 400,
                        largeurPastille(polices->bouton, "Reset to default") + 16, 40 };
}

/* fills r with the values typed; returns 1 if they are all correct */
int verifierReglages(TypeEcranReglages *ecran, TypeRemises *r)
{
    int correct = 1;
    for (int i = 0; i < NB_PALIERS; i++) {
        ecran->erreurs[2 * i] = NULL;
        ecran->erreurs[2 * i + 1] = NULL;
        if (!lireEntier(ecran->textes[2 * i], 3, &r->heures[i]) || r->heures[i] < 1)
            ecran->erreurs[2 * i] = "1 to 999.";
        else if (i > 0 && ecran->erreurs[2 * i - 2] == NULL && r->heures[i] >= r->heures[i - 1])
            ecran->erreurs[2 * i] = "Must go down.";

        if (!lireEntier(ecran->textes[2 * i + 1], 3, &r->pourcentages[i])
            || r->pourcentages[i] < 1 || r->pourcentages[i] > 100)
            ecran->erreurs[2 * i + 1] = "1 to 100.";
        else if (i > 0 && ecran->erreurs[2 * i - 1] == NULL
                 && r->pourcentages[i] <= r->pourcentages[i - 1])
            ecran->erreurs[2 * i + 1] = "Must go up.";

        if (ecran->erreurs[2 * i] != NULL || ecran->erreurs[2 * i + 1] != NULL)
            correct = 0;
    }
    return correct;
}

void gererEcranReglages(TypePolices *polices, TypeEcranReglages *ecran, TypeDonnees *donnees)
{
    Rectangle zones[NB_CHAMPS_REGLAGES];
    for (int i = 0; i < NB_CHAMPS_REGLAGES; i++)
        zones[i] = zoneChampReglages(i);
    ecran->champActif = choisirChamp(zones, NB_CHAMPS_REGLAGES, ecran->champActif);
    if (ecran->champActif != AUCUN_CHAMP)
        saisirTexte(ecran->textes[ecran->champActif], 0);

    if (boutonClique(zoneEnregistrerReglages(polices)) || IsKeyPressed(KEY_ENTER)) {
        TypeRemises lues;
        if (verifierReglages(ecran, &lues)) {
            donnees->connecte->remises = lues;
            sauvegarderUtilisateurs(donnees->utilisateurs);
        }
    }
    if (boutonClique(zoneDefaut(polices))) {
        TypeRemises defaut;
        remisesParDefaut(&defaut);
        initialiserEcranReglages(ecran, &defaut);
    }
}

void dessinerEcranReglages(TypePolices *polices, TypeEcranReglages *ecran)
{
    dessinerTitre(polices, "Automatic discounts");
    dessinerTexte(polices->texte, "Each discount applies to your listed price. 100% means free.",
                  244, 84, COULEUR_TEXTE_GRIS);

    for (int i = 0; i < NB_PALIERS; i++) {
        float x = xCartePalier(i) + 24;
        dessinerCarte((Rectangle){ xCartePalier(i), 130, 321, 242 });
        dessinerTexte(polices->bouton, nomsPaliers[i], x, 154, COULEUR_TEXTE);
        dessinerTexte(polices->texte, "Hours before expiry", x, 188, COULEUR_TEXTE_GRIS);
        dessinerTexte(polices->texte, "Discount %", x, 276, COULEUR_TEXTE_GRIS);
    }
    for (int i = 0; i < NB_CHAMPS_REGLAGES; i++) {
        Rectangle r = zoneChampReglages(i);
        if (ecran->erreurs[i] != NULL)
            dessinerTexteDroite(polices->texte, ecran->erreurs[i], r.x + r.width, r.y - 25,
                                COULEUR_ROUGE);
        dessinerZoneTexte(polices->texte, r, ecran->textes[i], 0, ecran->champActif == i);
    }

    dessinerBouton(polices->bouton, zoneEnregistrerReglages(polices), "Save", COULEUR_VERT, WHITE);
    dessinerBouton(polices->bouton, zoneDefaut(polices), "Reset to default", COULEUR_VERT_CLAIR,
                   COULEUR_TEXTE_VERT);
}
