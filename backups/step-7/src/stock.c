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
    ecran->idErreur = 0;
    initialiserPanneauRetrait(&ecran->retrait);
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

    if (gererPanneauRetrait(&ecran->retrait, donnees) == RETRAIT_DEMANDE_ANNULATION) {
        ecran->mode = MODE_ANNULATION;
        return;
    }

    if (boutonClique(zoneAjouter(polices))) {
        ouvrirFormulaire(&ecran->formulaire, NULL, 0);
        ecran->mode = MODE_FORMULAIRE;
        return;
    }

    int i = 0;
    for (TypeCelluleProduit *p = donnees->produits; p != NULL; p = p->suivant) {
        if (p->donnee.idVendeur == donnees->connecte->id) {
            Rectangle ligne = zoneLigne(ecran, i);
            int reserve = produitReserve(donnees->reservations, p->donnee.id);
            if (boutonCliqueDansZone(zoneModifier(ligne), zoneListeStock)) {
                ouvrirFormulaire(&ecran->formulaire, &p->donnee, reserve);
                ecran->mode = MODE_FORMULAIRE;
                ecran->idErreur = 0;
                return;
            }
            if (boutonCliqueDansZone(zoneSupprimer(ligne), zoneListeStock)) {
                if (reserve)
                    ecran->idErreur = p->donnee.id;
                else {
                    ecran->idChoisi = p->donnee.id;
                    ecran->mode = MODE_SUPPRESSION;
                    ecran->idErreur = 0;
                }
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

void gererAnnulation(TypeEcranStock *ecran, TypeDonnees *donnees)
{
    int reponse = gererConfirmation();
    TypeReservation *r = rechercherReservation(donnees->reservations,
                                               ecran->retrait.idReservation);
    if (reponse == CONFIRMATION_OUI && r != NULL && r->statut == STATUT_ACTIVE) {
        annulerReservation(r, STATUT_ANNULEE, donnees->produits);
        sauvegarderProduits(donnees->produits);
        sauvegarderReservations(donnees->reservations);
        initialiserPanneauRetrait(&ecran->retrait);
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
    } else if (ecran->mode == MODE_SUPPRESSION)
        gererSuppression(ecran, donnees);
    else
        gererAnnulation(ecran, donnees);
}

void dessinerLigneStock(TypePolices *polices, Rectangle ligne, TypeProduit *p,
                        TypeRemises *remises, time_t maintenant, int erreur)
{
    dessinerCarte(ligne);
    dessinerArrondi((Rectangle){ ligne.x + 16, ligne.y + 16, 56, 56 }, 12,
                    couleurCategorie(p->categorie));
    dessinerTexteCoupe(polices->bouton, p->nom, 332, ligne.y + 22, 296, COULEUR_TEXTE);

    const char *temps = texteTempsRestant(p->expiration, maintenant);
    if (erreur)
        dessinerTexte(polices->texte, "Reserved: it cannot be deleted.", 332, ligne.y + 50,
                      COULEUR_ROUGE);
    else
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
    dessinerPanneauRetrait(polices, &ecran->retrait, donnees);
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
                               &donnees->connecte->remises, maintenant,
                               ecran->idErreur == p->donnee.id);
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
    else if (ecran->mode == MODE_SUPPRESSION) {
        TypeProduit *p = rechercherProduit(donnees->produits, ecran->idChoisi);
        if (p != NULL)
            dessinerConfirmation(polices, "Delete this product?", p->nom, "Yes, delete");
    } else {
        TypeReservation *r = rechercherReservation(donnees->reservations,
                                                   ecran->retrait.idReservation);
        if (r != NULL)
            dessinerConfirmation(polices, "Cancel this reservation?", texteCode(r->numero),
                                 "Yes, cancel");
    }
}
