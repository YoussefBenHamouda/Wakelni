#include <string.h>
#include <time.h>
#include "raylib.h"
#include "ui.h"
#include "dates.h"
#include "formulaire.h"

#define CHAMP_NOM 0
#define CHAMP_PRIX_ORIGINAL 1
#define CHAMP_PRIX_AFFICHE 2
#define CHAMP_QUANTITE 3
#define CHAMP_DATE 4
#define CHAMP_HEURE 5

const char *etiquettesFormulaire[NB_CHAMPS_FORMULAIRE] = {
    "Product name", "Original price (TND)", "Listed price (TND)",
    "Available quantity", "Expiry date (DD/MM/YYYY)", "Expiry time (HH:MM)"
};

Rectangle zonesFormulaire[NB_CHAMPS_FORMULAIRE] = {
    { 276, 126, 648, 48 },
    { 276, 302, 312, 48 },
    { 612, 302, 312, 48 },
    { 276, 398, 312, 48 },
    { 276, 494, 312, 48 },
    { 612, 494, 312, 48 }
};

/* index 0 is "On" (remiseAuto = 1), index 1 is "Off" (remiseAuto = 0) */
const char *textesRemise[2] = { "On", "Off" };

/* reserve = 1 when the product is in an active reservation: its expiry cannot change */
void ouvrirFormulaire(TypeFormulaire *f, TypeProduit *p, int reserve)
{
    for (int i = 0; i < NB_CHAMPS_FORMULAIRE; i++) {
        f->textes[i][0] = '\0';
        f->erreurs[i] = NULL;
    }
    f->champActif = AUCUN_CHAMP;
    f->reserve = reserve;
    f->ancienneExpiration = 0;
    if (p == NULL) {
        f->idProduit = 0;
        f->categorie = CATEGORIE_BOULANGERIE;
        f->remiseAuto = 1;
        return;
    }
    f->idProduit = p->id;
    f->categorie = p->categorie;
    f->remiseAuto = p->remiseAuto;
    f->ancienneExpiration = p->expiration;
    strcpy(f->textes[CHAMP_NOM], p->nom);
    strcpy(f->textes[CHAMP_PRIX_ORIGINAL], texteMontant(p->prixOriginal));
    strcpy(f->textes[CHAMP_PRIX_AFFICHE], texteMontant(p->prixAffiche));
    strcpy(f->textes[CHAMP_QUANTITE], TextFormat("%d", p->quantite));
    ecrireDate(p->expiration, f->textes[CHAMP_DATE], f->textes[CHAMP_HEURE]);
}

/* pills: the 5 categories on line 0, On/Off on line 1 */
Rectangle zonePastilleFormulaire(TypePolices *polices, int ligne, int i)
{
    float x = 276, y = 222;
    if (ligne == 1) {
        x = 612;
        y = 402;
        if (i == 1)
            x += largeurPastille(polices->bouton, textesRemise[0]) + 8;
        return (Rectangle){ x, y, largeurPastille(polices->bouton, textesRemise[i]), 40 };
    }
    for (int j = 0; j < i; j++)
        x += largeurPastille(polices->bouton, nomCategorie(j)) + 8;
    return (Rectangle){ x, y, largeurPastille(polices->bouton, nomCategorie(i)), 40 };
}

Rectangle zoneEnregistrer(void)
{
    return (Rectangle){ 276, 580, 120, 40 };
}

Rectangle zoneAnnuler(void)
{
    return (Rectangle){ 408, 580, 120, 40 };
}

/* fills p with the values typed; returns 1 if every field is correct */
int verifierFormulaire(TypeFormulaire *f, TypeProduit *p)
{
    int jour, mois, annee, heure, minute;
    for (int i = 0; i < NB_CHAMPS_FORMULAIRE; i++)
        f->erreurs[i] = NULL;

    if (strlen(f->textes[CHAMP_NOM]) == 0)
        f->erreurs[CHAMP_NOM] = "Required.";
    if (!lirePrix(f->textes[CHAMP_PRIX_ORIGINAL], &p->prixOriginal))
        f->erreurs[CHAMP_PRIX_ORIGINAL] = "A price like 2.500 (max 999.999).";
    if (!lirePrix(f->textes[CHAMP_PRIX_AFFICHE], &p->prixAffiche))
        f->erreurs[CHAMP_PRIX_AFFICHE] = "A price like 2.500 (max 999.999).";
    else if (f->erreurs[CHAMP_PRIX_ORIGINAL] == NULL && p->prixAffiche > p->prixOriginal)
        f->erreurs[CHAMP_PRIX_AFFICHE] = "Not above the original price.";

    if (!lireEntier(f->textes[CHAMP_QUANTITE], 3, &p->quantite))
        f->erreurs[CHAMP_QUANTITE] = "A whole number (max 999).";
    else if (f->idProduit == 0 && p->quantite < 1)
        f->erreurs[CHAMP_QUANTITE] = "At least 1.";

    int etatDate = verifierDate(f->textes[CHAMP_DATE], &jour, &mois, &annee);
    int etatHeure = verifierHeure(f->textes[CHAMP_HEURE], &heure, &minute);
    if (etatDate == DATE_MAL_ECRITE)
        f->erreurs[CHAMP_DATE] = "Write it like 25/12/2026.";
    else if (etatDate == DATE_IMPOSSIBLE)
        f->erreurs[CHAMP_DATE] = "This date does not exist.";
    if (etatHeure == DATE_MAL_ECRITE)
        f->erreurs[CHAMP_HEURE] = "Write it like 18:30.";
    else if (etatHeure == DATE_IMPOSSIBLE)
        f->erreurs[CHAMP_HEURE] = "This time does not exist.";
    if (etatDate == DATE_CORRECTE && etatHeure == DATE_CORRECTE) {
        p->expiration = creerDate(jour, mois, annee, heure, minute);
        /* the boxes only show minutes, so the old expiry is compared minute by minute */
        if (f->reserve && p->expiration / 60 != f->ancienneExpiration / 60)
            f->erreurs[CHAMP_DATE] = "Reserved: the expiry cannot change.";
        else if (f->reserve)
            p->expiration = f->ancienneExpiration;
        else if (p->expiration == -1)
            f->erreurs[CHAMP_DATE] = "This date does not exist.";
        else if (p->expiration <= time(NULL))
            f->erreurs[CHAMP_DATE] = "Must be in the future.";
    }

    for (int i = 0; i < NB_CHAMPS_FORMULAIRE; i++)
        if (f->erreurs[i] != NULL)
            return 0;
    return 1;
}

int enregistrerProduit(TypeFormulaire *f, TypeDonnees *donnees)
{
    TypeProduit lu;
    if (!verifierFormulaire(f, &lu))
        return FORMULAIRE_OUVERT;

    strcpy(lu.nom, f->textes[CHAMP_NOM]);
    lu.categorie = f->categorie;
    lu.remiseAuto = f->remiseAuto;

    if (f->idProduit == 0) {
        lu.id = nouvelIdProduit(donnees->produits);
        lu.idVendeur = donnees->connecte->id;
        donnees->produits = insererProduit(donnees->produits, lu);
    } else {
        TypeProduit *p = rechercherProduit(donnees->produits, f->idProduit);
        if (p == NULL)
            return FORMULAIRE_FERME;
        lu.id = p->id;
        lu.idVendeur = p->idVendeur;
        *p = lu;
    }
    sauvegarderProduits(donnees->produits);
    return FORMULAIRE_FERME;
}

int gererFormulaire(TypePolices *polices, TypeFormulaire *f, TypeDonnees *donnees)
{
    for (int i = 0; i < NB_CATEGORIES; i++)
        if (boutonClique(zonePastilleFormulaire(polices, 0, i)))
            f->categorie = i;
    for (int i = 0; i < 2; i++)
        if (boutonClique(zonePastilleFormulaire(polices, 1, i)))
            f->remiseAuto = (i == 0);

    f->champActif = choisirChamp(zonesFormulaire, NB_CHAMPS_FORMULAIRE, f->champActif);
    if (f->champActif != AUCUN_CHAMP)
        saisirTexte(f->textes[f->champActif], f->champActif == CHAMP_NOM);

    if (boutonClique(zoneEnregistrer()) || IsKeyPressed(KEY_ENTER))
        return enregistrerProduit(f, donnees);
    if (boutonClique(zoneAnnuler()))
        return FORMULAIRE_FERME;
    return FORMULAIRE_OUVERT;
}

void dessinerPastilleChoix(Font police, Rectangle r, const char *texte, int choisie)
{
    if (choisie)
        dessinerBouton(police, r, texte, COULEUR_VERT, WHITE);
    else
        dessinerBouton(police, r, texte, COULEUR_VERT_CLAIR, COULEUR_TEXTE_VERT);
}

void dessinerFormulaire(TypePolices *polices, TypeFormulaire *f)
{
    if (f->idProduit == 0)
        dessinerTitre(polices, "Add product");
    else
        dessinerTitre(polices, "Edit product");
    dessinerCarte((Rectangle){ 244, 84, 712, 560 });

    for (int i = 0; i < NB_CHAMPS_FORMULAIRE; i++) {
        Rectangle r = zonesFormulaire[i];
        dessinerTexte(polices->texte, etiquettesFormulaire[i], r.x, r.y - 22, COULEUR_TEXTE_GRIS);
        dessinerZoneTexte(polices->texte, r, f->textes[i], 0, f->champActif == i);
        if (f->erreurs[i] != NULL)
            dessinerTexte(polices->texte, f->erreurs[i], r.x, r.y + 52, COULEUR_ROUGE);
    }

    dessinerTexte(polices->texte, "Category", 276, 200, COULEUR_TEXTE_GRIS);
    for (int i = 0; i < NB_CATEGORIES; i++)
        dessinerPastilleChoix(polices->bouton, zonePastilleFormulaire(polices, 0, i),
                              nomCategorie(i), f->categorie == i);

    dessinerTexte(polices->texte, "Automatic discount", 612, 376, COULEUR_TEXTE_GRIS);
    for (int i = 0; i < 2; i++)
        dessinerPastilleChoix(polices->bouton, zonePastilleFormulaire(polices, 1, i),
                              textesRemise[i], f->remiseAuto == (i == 0));

    dessinerBouton(polices->bouton, zoneEnregistrer(), "Save", COULEUR_VERT, WHITE);
    dessinerBouton(polices->bouton, zoneAnnuler(), "Cancel", COULEUR_VERT_CLAIR,
                   COULEUR_TEXTE_VERT);
}
