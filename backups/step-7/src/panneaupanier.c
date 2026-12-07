#include <string.h>
#include <time.h>
#include "raylib.h"
#include "ui.h"
#include "panneaupanier.h"

#define X_PANNEAU 1004
#define LARGEUR_PANNEAU 252
#define PAS_ARTICLE 80

Rectangle zoneArticles = { X_PANNEAU, 70, LARGEUR_PANNEAU, 440 };

void initialiserPanneauPanier(TypePanneauPanier *panneau)
{
    panneau->articles = NULL;
    panneau->decalage = 0;
    panneau->erreur = NULL;
    panneau->nomErreur[0] = '\0';
}

void viderPanneauPanier(TypePanneauPanier *panneau)
{
    libererPanier(&panneau->articles);
    initialiserPanneauPanier(panneau);
}

void montrerErreur(TypePanneauPanier *panneau, const char *erreur, const char *nom)
{
    panneau->erreur = erreur;
    strcpy(panneau->nomErreur, nom);
}

/* "Add" on a card, or "+" on a cart line: never more than the quantity available */
void ajouterAuPanier(TypePanneauPanier *panneau, TypeProduit *p)
{
    TypeArticle *article = rechercherArticle(panneau->articles, p->id);
    int dejaPris = 0;
    if (article != NULL)
        dejaPris = article->quantite;
    if (dejaPris >= p->quantite) {
        montrerErreur(panneau, "No more available:", p->nom);
        return;
    }
    panneau->erreur = NULL;
    if (article != NULL)
        article->quantite++;
    else {
        TypeArticle nouveau = { p->id, 1 };
        panneau->articles = insererArticle(panneau->articles, nouveau);
    }
}

Rectangle zoneArticle(TypePanneauPanier *panneau, int i)
{
    return (Rectangle){ X_PANNEAU, zoneArticles.y + i * PAS_ARTICLE - panneau->decalage,
                        LARGEUR_PANNEAU, 68 };
}

Rectangle zoneMoins(Rectangle article)
{
    return (Rectangle){ article.x, article.y + 28, 40, 40 };
}

Rectangle zonePlus(Rectangle article)
{
    return (Rectangle){ article.x + 88, article.y + 28, 40, 40 };
}

Rectangle zoneRetirer(Rectangle article)
{
    return (Rectangle){ article.x + article.width - 40, article.y + 28, 40, 40 };
}

Rectangle zoneReserver(void)
{
    return (Rectangle){ X_PANNEAU, 604, LARGEUR_PANNEAU, 40 };
}

int compterArticles(TypeCelluleArticle *L)
{
    int n = 0;
    for (TypeCelluleArticle *a = L; a != NULL; a = a->suivant)
        n++;
    return n;
}

void reserver(TypePanneauPanier *panneau, TypeDonnees *donnees)
{
    TypeProduit *p = produitIndisponible(donnees, panneau->articles);
    if (p != NULL) {
        montrerErreur(panneau, "No longer available:", p->nom);
        return;
    }
    int correct = reserverPanier(donnees, panneau->articles);
    viderPanneauPanier(panneau);
    if (!correct)
        montrerErreur(panneau, "No free pickup code.", "Some shops were not reserved.");
}

/* returns 1 when a reservation was just made */
int gererPanneauPanier(TypePanneauPanier *panneau, TypeDonnees *donnees)
{
    int n = compterArticles(panneau->articles);
    panneau->decalage = defiler(zoneArticles, panneau->decalage, n * PAS_ARTICLE);

    int i = 0;
    TypeCelluleArticle *a = panneau->articles;
    while (a != NULL) {
        Rectangle article = zoneArticle(panneau, i);
        int idProduit = a->donnee.idProduit;
        TypeProduit *p = rechercherProduit(donnees->produits, idProduit);
        a = a->suivant;
        i++;

        if (boutonCliqueDansZone(zoneRetirer(article), zoneArticles)) {
            panneau->articles = supprimerArticle(panneau->articles, idProduit);
            panneau->erreur = NULL;
        } else if (boutonCliqueDansZone(zoneMoins(article), zoneArticles)) {
            TypeArticle *x = rechercherArticle(panneau->articles, idProduit);
            x->quantite--;
            if (x->quantite == 0)
                panneau->articles = supprimerArticle(panneau->articles, idProduit);
            panneau->erreur = NULL;
        } else if (p != NULL && boutonCliqueDansZone(zonePlus(article), zoneArticles))
            ajouterAuPanier(panneau, p);
    }

    if (panneau->articles != NULL && boutonClique(zoneReserver())) {
        reserver(panneau, donnees);
        return panneau->erreur == NULL;
    }
    return 0;
}

void dessinerArticle(TypePolices *polices, Rectangle article, TypeArticle *x, TypeProduit *p,
                     int prix)
{
    dessinerTexteCoupe(polices->ligne, p->nom, article.x, article.y, 160, COULEUR_TEXTE);
    dessinerTexteDroite(polices->bouton, texteMontant(prix * x->quantite),
                        article.x + article.width, article.y, COULEUR_TEXTE);

    dessinerBouton(polices->bouton, zoneMoins(article), "-", COULEUR_VERT_CLAIR, COULEUR_TEXTE_VERT);
    const char *quantite = TextFormat("x%d", x->quantite);
    float largeur = MeasureTextEx(polices->ligne, quantite, polices->ligne.baseSize, 0).x;
    dessinerTexte(polices->ligne, quantite, article.x + 64 - largeur / 2, article.y + 38,
                  COULEUR_TEXTE);
    dessinerBouton(polices->bouton, zonePlus(article), "+", COULEUR_VERT_CLAIR, COULEUR_TEXTE_VERT);
    dessinerBouton(polices->bouton, zoneRetirer(article), "x", COULEUR_ROUGE_CLAIR, COULEUR_ROUGE);
}

void dessinerPanneauPanier(TypePolices *polices, TypePanneauPanier *panneau,
                           TypeDonnees *donnees)
{
    DrawRectangle(980, 0, 300, HAUTEUR_FENETRE, COULEUR_CARTE);
    dessinerTexte(polices->titrePanneau, "Your cart", X_PANNEAU, 26, COULEUR_TEXTE);

    if (panneau->articles == NULL)
        dessinerTexte(polices->texte, "Your cart is empty.", X_PANNEAU, 74, COULEUR_TEXTE_GRIS);

    time_t maintenant = time(NULL);
    int total = 0, i = 0;
    BeginScissorMode(zoneArticles.x, zoneArticles.y, zoneArticles.width, zoneArticles.height);
    for (TypeCelluleArticle *a = panneau->articles; a != NULL; a = a->suivant) {
        TypeProduit *p = rechercherProduit(donnees->produits, a->donnee.idProduit);
        if (p != NULL) {
            int prix = prixDuProduit(donnees, p, maintenant);
            dessinerArticle(polices, zoneArticle(panneau, i), &a->donnee, p, prix);
            total += prix * a->donnee.quantite;
        }
        i++;
    }
    EndScissorMode();

    if (panneau->erreur != NULL) {
        dessinerTexte(polices->texte, panneau->erreur, X_PANNEAU, 516, COULEUR_ROUGE);
        dessinerTexteCoupe(polices->texte, panneau->nomErreur, X_PANNEAU, 536, LARGEUR_PANNEAU,
                           COULEUR_ROUGE);
    }

    dessinerTexte(polices->ligne, "Total", X_PANNEAU, 568, COULEUR_TEXTE);
    dessinerTexteDroite(polices->montant, TextFormat("%s TND", texteMontant(total)),
                        X_PANNEAU + LARGEUR_PANNEAU, 560, COULEUR_TEXTE);
    dessinerBouton(polices->bouton, zoneReserver(), "Reserve", COULEUR_VERT, WHITE);
    dessinerTexte(polices->texte, "Pay at the shop.", X_PANNEAU, 660, COULEUR_TEXTE_GRIS);
    dessinerTexte(polices->texte, "One pickup code per shop.", X_PANNEAU, 680, COULEUR_TEXTE_GRIS);
}
