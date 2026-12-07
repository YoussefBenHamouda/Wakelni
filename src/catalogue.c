#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "raylib.h"
#include "ui.h"
#include "dates.h"
#include "catalogue.h"

#define HAUT_CARTES 194
#define LARGEUR_CARTE 348
#define HAUTEUR_CARTE 213
#define PAS_COLONNE 364
#define PAS_RANGEE 229

Rectangle zoneCartes = { 244, HAUT_CARTES, 712, HAUTEUR_FENETRE - HAUT_CARTES };
Rectangle zoneRecherche = { 244, 74, 712, 48 };

void initialiserEcranCatalogue(TypeEcranCatalogue *ecran)
{
    ecran->recherche[0] = '\0';
    ecran->rechercheUtilisee[0] = '\0';
    ecran->rechercheActive = 0;
    ecran->categorie = TOUTES_CATEGORIES;
    ecran->decalage = 0;
    ecran->aReconstruire = 1;
    ecran->liste = NULL;
}

/* insertion in a sorted list: the cell goes before the first product that expires later */
TypeCelluleTri *insererTrie(TypeCelluleTri *L, TypeProduit *x)
{
    TypeCelluleTri *p, *nouveau = malloc(sizeof(TypeCelluleTri));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante\n");
        return L;
    }
    nouveau->produit = x;
    if (L == NULL || x->expiration < L->produit->expiration) {
        nouveau->suivant = L;
        return nouveau;
    }
    p = L;
    while (p->suivant != NULL && p->suivant->produit->expiration <= x->expiration)
        p = p->suivant;
    nouveau->suivant = p->suivant;
    p->suivant = nouveau;
    return L;
}

/* frees only the cells: the products belong to the main list */
void libererListeTri(TypeCelluleTri **pL)
{
    TypeCelluleTri *p;
    while (*pL != NULL) {
        p = *pL;
        *pL = (*pL)->suivant;
        free(p);
    }
}

int produitVisible(TypeEcranCatalogue *ecran, TypeProduit *p, time_t maintenant)
{
    if (p->expiration <= maintenant || p->quantite == 0)
        return 0;
    if (ecran->categorie != TOUTES_CATEGORIES && p->categorie != ecran->categorie)
        return 0;
    return contientSansCasse(p->nom, ecran->recherche);
}

void reconstruireListe(TypeEcranCatalogue *ecran, TypeDonnees *donnees)
{
    time_t maintenant = time(NULL);
    libererListeTri(&ecran->liste);
    for (TypeCelluleProduit *p = donnees->produits; p != NULL; p = p->suivant)
        if (produitVisible(ecran, &p->donnee, maintenant))
            ecran->liste = insererTrie(ecran->liste, &p->donnee);
    strcpy(ecran->rechercheUtilisee, ecran->recherche);
    ecran->decalage = 0;
    ecran->aReconstruire = 0;
}

int compterCartes(TypeCelluleTri *L)
{
    int n = 0;
    for (TypeCelluleTri *p = L; p != NULL; p = p->suivant)
        n++;
    return n;
}

/* pill 0 is "All", pill i is the category i - 1 */
const char *nomPastille(int i)
{
    if (i == 0)
        return "All";
    return nomCategorie(i - 1);
}

Rectangle zonePastilleCategorie(TypePolices *polices, int i)
{
    float x = 244;
    for (int j = 0; j < i; j++)
        x += largeurPastille(polices->bouton, nomPastille(j)) + 8;
    return (Rectangle){ x, 138, largeurPastille(polices->bouton, nomPastille(i)), 40 };
}

Rectangle zoneCarte(TypeEcranCatalogue *ecran, int i)
{
    return (Rectangle){ 244 + (i % 2) * PAS_COLONNE,
                        HAUT_CARTES + (i / 2) * PAS_RANGEE - ecran->decalage,
                        LARGEUR_CARTE, HAUTEUR_CARTE };
}

Rectangle zoneAjouterCarte(Rectangle carte)
{
    return (Rectangle){ carte.x + carte.width - 83, carte.y + 161, 67, 40 };
}

void gererEcranCatalogue(TypePolices *polices, TypeEcranCatalogue *ecran,
                         TypePanneauPanier *panneau, TypeDonnees *donnees)
{
    if (boutonClique(zoneRecherche) || IsKeyPressed(KEY_TAB))
        ecran->rechercheActive = 1;
    if (ecran->rechercheActive)
        saisirTexte(ecran->recherche, 1);

    for (int i = 0; i <= NB_CATEGORIES; i++)
        if (boutonClique(zonePastilleCategorie(polices, i)) && ecran->categorie != i - 1) {
            ecran->categorie = i - 1;
            ecran->aReconstruire = 1;
        }

    /* the list is sorted by expiry, so the first card is always the next one to expire */
    if (ecran->liste != NULL && ecran->liste->produit->expiration <= time(NULL))
        ecran->aReconstruire = 1;
    if (strcmp(ecran->recherche, ecran->rechercheUtilisee) != 0)
        ecran->aReconstruire = 1;
    if (ecran->aReconstruire)
        reconstruireListe(ecran, donnees);

    int n = compterCartes(ecran->liste);
    ecran->decalage = defiler(zoneCartes, ecran->decalage, ((n + 1) / 2) * PAS_RANGEE);

    int i = 0;
    for (TypeCelluleTri *c = ecran->liste; c != NULL; c = c->suivant) {
        if (boutonCliqueDansZone(zoneAjouterCarte(zoneCarte(ecran, i)), zoneCartes))
            ajouterAuPanier(panneau, c->produit);
        i++;
    }
}

void dessinerBadge(TypePolices *polices, Rectangle carte, int prixOriginal, int prix)
{
    const char *texte;
    Color fond = COULEUR_ORANGE, couleurTexte = COULEUR_TEXTE;
    if (prix == 0) {
        texte = "Free";
        fond = COULEUR_VERT_CLAIR;
        couleurTexte = COULEUR_TEXTE_VERT;
    } else if (prix < prixOriginal)
        texte = TextFormat("-%d%%", pourcentageReduction(prixOriginal, prix));
    else
        return;
    float largeur = MeasureTextEx(polices->petit, texte, polices->petit.baseSize, 0).x + 24;
    Rectangle r = { carte.x + carte.width - 16 - largeur, carte.y + 28, largeur, 24 };
    dessinerBouton(polices->petit, r, texte, fond, couleurTexte);
}

void dessinerCarteProduit(TypePolices *polices, Rectangle carte, TypeProduit *p,
                          TypeDonnees *donnees, time_t maintenant)
{
    float x = carte.x + 16;
    int prix = prixDuProduit(donnees, p, maintenant);

    dessinerCarte(carte);
    /* only the top corners are round: the bottom of the band is covered by a white strip */
    dessinerArrondi((Rectangle){ carte.x, carte.y, carte.width, 100 }, 20,
                    couleurCategorie(p->categorie));
    DrawRectangle(carte.x, carte.y + 80, carte.width, 20, COULEUR_CARTE);
    dessinerTexte(polices->titrePanneau, nomCategorie(p->categorie), x, carte.y + 26,
                  COULEUR_TEXTE_GRIS);
    dessinerBadge(polices, carte, p->prixOriginal, prix);

    dessinerTexteCoupe(polices->bouton, p->nom, x, carte.y + 94, carte.width - 32, COULEUR_TEXTE);
    TypeUtilisateur *vendeur = rechercherParId(donnees->utilisateurs, p->idVendeur);
    if (vendeur != NULL)
        dessinerTexteCoupe(polices->texte,
                           TextFormat("%s, %s", vendeur->nomBoutique, vendeur->quartier),
                           x, carte.y + 120, carte.width - 32, COULEUR_TEXTE_GRIS);
    dessinerTexte(polices->texte, texteTempsRestant(p->expiration, maintenant), x, carte.y + 141,
                  COULEUR_ORANGE);

    const char *texte = texteMontant(prix);
    dessinerTexte(polices->titrePanneau, texte, x, carte.y + 168, COULEUR_TEXTE);
    float apres = x + MeasureTextEx(polices->titrePanneau, texte, polices->titrePanneau.baseSize,
                                    0).x + 8;
    if (prix < p->prixOriginal) {
        texte = texteMontant(p->prixOriginal);
        float largeur = MeasureTextEx(polices->texte, texte, polices->texte.baseSize, 0).x;
        dessinerTexte(polices->texte, texte, apres, carte.y + 175, COULEUR_TEXTE_GRIS);
        DrawRectangle(apres, carte.y + 184, largeur, 1, COULEUR_TEXTE_GRIS);
    }
    dessinerBouton(polices->bouton, zoneAjouterCarte(carte), "Add", COULEUR_VERT, WHITE);
}

void dessinerEcranCatalogue(TypePolices *polices, TypeEcranCatalogue *ecran,
                            TypeDonnees *donnees)
{
    dessinerTitre(polices, "Rescue something today");
    dessinerZoneRecherche(polices->ligne, zoneRecherche, ecran->recherche, "Search by name",
                          ecran->rechercheActive);

    for (int i = 0; i <= NB_CATEGORIES; i++) {
        if (ecran->categorie == i - 1)
            dessinerBouton(polices->bouton, zonePastilleCategorie(polices, i), nomPastille(i),
                           COULEUR_VERT, WHITE);
        else
            dessinerBouton(polices->bouton, zonePastilleCategorie(polices, i), nomPastille(i),
                           COULEUR_CARTE, COULEUR_TEXTE);
    }

    if (ecran->liste == NULL) {
        const char *phrase = "No products available right now.";
        if (strlen(ecran->recherche) > 0 || ecran->categorie != TOUTES_CATEGORIES)
            phrase = "No product matches your search.";
        dessinerTexte(polices->texte, phrase, 244, HAUT_CARTES + 8, COULEUR_TEXTE_GRIS);
        return;
    }

    time_t maintenant = time(NULL);
    BeginScissorMode(zoneCartes.x - 20, zoneCartes.y, zoneCartes.width + 40, zoneCartes.height);
    int i = 0;
    for (TypeCelluleTri *c = ecran->liste; c != NULL; c = c->suivant) {
        dessinerCarteProduit(polices, zoneCarte(ecran, i), c->produit, donnees, maintenant);
        i++;
    }
    EndScissorMode();
}
