#include <time.h>
#include "raylib.h"
#include "ui.h"
#include "dates.h"
#include "stock.h"

#define HAUT_LISTE 80
#define PAS_LIGNE 104

Rectangle zoneListeStock = { 244, HAUT_LISTE, 712, HAUTEUR_FENETRE - HAUT_LISTE };

void initialiserEcranStock(TypeEcranStock *ecran)
{
    ecran->mode = MODE_LISTE;
    ecran->decalage = 0;
    ecran->idChoisi = 0;
}

Rectangle zoneAjouter(TypePolices *polices)
{
    float largeur = largeurPastille(polices->bouton, "Add product");
    return (Rectangle){ 956 - largeur, 24, largeur, 40 };
}

/* i = place of the product in the seller's list */
Rectangle zoneLigne(TypeEcranStock *ecran, int i)
{
    return (Rectangle){ 244, HAUT_LISTE + i * PAS_LIGNE - ecran->decalage, 712, 88 };
}

Rectangle zoneModifier(Rectangle ligne)
{
    return (Rectangle){ 774, ligne.y + 24, 66, 40 };
}

Rectangle zoneSupprimer(Rectangle ligne)
{
    return (Rectangle){ 857, ligne.y + 24, 83, 40 };
}

int compterProduitsVendeur(TypeDonnees *donnees)
{
    int n = 0;
    for (TypeCelluleProduit *p = donnees->produits; p != NULL; p = p->suivant)
        if (p->donnee.idVendeur == donnees->connecte->id)
            n++;
    return n;
}

void gererListe(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees)
{
    int n = compterProduitsVendeur(donnees);
    ecran->decalage = defiler(zoneListeStock, ecran->decalage, n * PAS_LIGNE);

    if (boutonClique(zoneAjouter(polices))) {
        ouvrirFormulaire(&ecran->formulaire, NULL);
        ecran->mode = MODE_FORMULAIRE;
        return;
    }

    int i = 0;
    for (TypeCelluleProduit *p = donnees->produits; p != NULL; p = p->suivant) {
        if (p->donnee.idVendeur == donnees->connecte->id) {
            Rectangle ligne = zoneLigne(ecran, i);
            if (boutonCliqueDansZone(zoneModifier(ligne), zoneListeStock)) {
                ouvrirFormulaire(&ecran->formulaire, &p->donnee);
                ecran->mode = MODE_FORMULAIRE;
                return;
            }
            if (boutonCliqueDansZone(zoneSupprimer(ligne), zoneListeStock)) {
                ecran->idChoisi = p->donnee.id;
                ecran->mode = MODE_SUPPRESSION;
                return;
            }
            i++;
        }
    }
}

void gererSuppression(TypeEcranStock *ecran, TypeDonnees *donnees)
{
    int reponse = gererConfirmation();
    if (reponse == CONFIRMATION_OUI) {
        donnees->produits = supprimerProduit(donnees->produits, ecran->idChoisi);
        sauvegarderProduits(donnees->produits);
    }
    if (reponse != CONFIRMATION_ATTENTE)
        ecran->mode = MODE_LISTE;
}

void gererEcranStock(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees)
{
    if (ecran->mode == MODE_LISTE)
        gererListe(polices, ecran, donnees);
    else if (ecran->mode == MODE_FORMULAIRE) {
        if (gererFormulaire(polices, &ecran->formulaire, donnees) == FORMULAIRE_FERME)
            ecran->mode = MODE_LISTE;
    } else
        gererSuppression(ecran, donnees);
}

void dessinerLigneStock(TypePolices *polices, Rectangle ligne, TypeProduit *p,
                        TypeRemises *remises, time_t maintenant)
{
    dessinerCarte(ligne);
    dessinerArrondi((Rectangle){ ligne.x + 16, ligne.y + 16, 56, 56 }, 12,
                    couleurCategorie(p->categorie));
    dessinerTexteCoupe(polices->bouton, p->nom, 332, ligne.y + 22, 296, COULEUR_TEXTE);

    const char *temps = texteTempsRestant(p->expiration, maintenant);
    dessinerTexte(polices->texte, TextFormat("%d in stock, %s", p->quantite, temps),
                  332, ligne.y + 50, COULEUR_TEXTE_GRIS);

    int prix = prixActuel(p, remises, maintenant);
    dessinerTexte(polices->bouton, TextFormat("%s TND", texteMontant(prix)), 640, ligne.y + 34,
                  COULEUR_TEXTE);
    dessinerBouton(polices->bouton, zoneModifier(ligne), "Edit", COULEUR_VERT_CLAIR,
                   COULEUR_TEXTE_VERT);
    dessinerBouton(polices->bouton, zoneSupprimer(ligne), "Delete", COULEUR_ROUGE_CLAIR,
                   COULEUR_ROUGE);
}

void dessinerListe(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees)
{
    dessinerTitre(polices, "My stock");
    dessinerBouton(polices->bouton, zoneAjouter(polices), "Add product", COULEUR_VERT, WHITE);

    if (compterProduitsVendeur(donnees) == 0) {
        dessinerTexte(polices->texte, "No products yet. Click \"Add product\" to add one.",
                      244, HAUT_LISTE + 8, COULEUR_TEXTE_GRIS);
        return;
    }

    time_t maintenant = time(NULL);
    BeginScissorMode(zoneListeStock.x - 20, zoneListeStock.y, zoneListeStock.width + 40,
                     zoneListeStock.height);
    int i = 0;
    for (TypeCelluleProduit *p = donnees->produits; p != NULL; p = p->suivant) {
        if (p->donnee.idVendeur == donnees->connecte->id) {
            dessinerLigneStock(polices, zoneLigne(ecran, i), &p->donnee,
                               &donnees->connecte->remises, maintenant);
            i++;
        }
    }
    EndScissorMode();
}

void dessinerEcranStock(TypePolices *polices, TypeEcranStock *ecran, TypeDonnees *donnees)
{
    if (ecran->mode == MODE_LISTE)
        dessinerListe(polices, ecran, donnees);
    else if (ecran->mode == MODE_FORMULAIRE)
        dessinerFormulaire(polices, &ecran->formulaire);
    else {
        TypeProduit *p = rechercherProduit(donnees->produits, ecran->idChoisi);
        if (p != NULL)
            dessinerConfirmation(polices, "Delete this product?", p->nom, "Yes, delete");
    }
}
