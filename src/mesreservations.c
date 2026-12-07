#include "raylib.h"
#include "ui.h"
#include "mesreservations.h"

#define HAUT_LISTE_RESERVATIONS 80
#define PAS_LIGNE_RESERVATION 24
#define ESPACE_CARTES 16

Rectangle zoneListeReservations = { 244, HAUT_LISTE_RESERVATIONS, 712,
                                    HAUTEUR_FENETRE - HAUT_LISTE_RESERVATIONS };

void initialiserEcranReservations(TypeEcranReservations *ecran)
{
    ecran->decalage = 0;
    ecran->idChoisi = 0;
}

float hauteurCarteReservation(TypeReservation *r)
{
    return 128 + r->nbLignes * PAS_LIGNE_RESERVATION;
}

int estAMoi(TypeReservation *r, TypeDonnees *donnees)
{
    return r->idAcheteur == donnees->connecte->id;
}

float hauteurTotale(TypeDonnees *donnees)
{
    float total = 0;
    for (TypeCelluleReservation *p = donnees->reservations; p != NULL; p = p->suivant)
        if (estAMoi(&p->donnee, donnees))
            total += hauteurCarteReservation(&p->donnee) + ESPACE_CARTES;
    return total;
}

/* the newest reservation is shown first: the list is stored oldest first, so a card is placed
   from the bottom; avant = height of the cards stored before it */
Rectangle zoneCarteReservation(TypeEcranReservations *ecran, TypeReservation *r, float avant,
                               float total)
{
    float h = hauteurCarteReservation(r);
    float y = HAUT_LISTE_RESERVATIONS + total - avant - h - ESPACE_CARTES - ecran->decalage;
    return (Rectangle){ 244, y, 712, h };
}

Rectangle zoneAnnulerReservation(Rectangle carte)
{
    return (Rectangle){ carte.x + carte.width - 116, carte.y + carte.height - 56, 100, 40 };
}

void gererEcranReservations(TypeEcranReservations *ecran, TypeDonnees *donnees)
{
    if (ecran->idChoisi != 0) {
        int reponse = gererConfirmation();
        TypeReservation *r = rechercherReservation(donnees->reservations, ecran->idChoisi);
        if (reponse == CONFIRMATION_OUI && r != NULL && r->statut == STATUT_ACTIVE) {
            annulerReservation(r, STATUT_ANNULEE, donnees->produits);
            sauvegarderProduits(donnees->produits);
            sauvegarderReservations(donnees->reservations);
        }
        if (reponse != CONFIRMATION_ATTENTE)
            ecran->idChoisi = 0;
        return;
    }

    float total = hauteurTotale(donnees);
    ecran->decalage = defiler(zoneListeReservations, ecran->decalage, total);
    float avant = 0;
    for (TypeCelluleReservation *p = donnees->reservations; p != NULL; p = p->suivant) {
        TypeReservation *r = &p->donnee;
        if (estAMoi(r, donnees)) {
            Rectangle carte = zoneCarteReservation(ecran, r, avant, total);
            if (r->statut == STATUT_ACTIVE
                && boutonCliqueDansZone(zoneAnnulerReservation(carte), zoneListeReservations))
                ecran->idChoisi = r->id;
            avant += hauteurCarteReservation(r) + ESPACE_CARTES;
        }
    }
}

void dessinerStatut(TypePolices *polices, Rectangle carte, int statut)
{
    const char *texte = "Active";
    Color fond = COULEUR_VERT_CLAIR, couleur = COULEUR_TEXTE_VERT;
    if (statut == STATUT_RETIREE) {
        texte = "Picked up";
        fond = COULEUR_FOND;
        couleur = COULEUR_TEXTE_GRIS;
    } else if (statut == STATUT_ANNULEE) {
        texte = "Cancelled";
        fond = COULEUR_ROUGE_CLAIR;
        couleur = COULEUR_ROUGE;
    } else if (statut == STATUT_EXPIREE) {
        texte = "Expired";
        fond = COULEUR_ORANGE_CLAIR;
        couleur = COULEUR_ORANGE;
    }
    float largeur = MeasureTextEx(polices->petit, texte, polices->petit.baseSize, 0).x + 24;
    Rectangle r = { carte.x + carte.width - 16 - largeur, carte.y + 20, largeur, 24 };
    dessinerBouton(polices->petit, r, texte, fond, couleur);
}

void dessinerCarteReservation(TypePolices *polices, Rectangle carte, TypeReservation *r,
                              TypeDonnees *donnees)
{
    float x = carte.x + 16, droite = carte.x + carte.width - 16;
    dessinerCarte(carte);
    dessinerTexte(polices->titrePanneau, texteCode(r->numero), x, carte.y + 16, COULEUR_TEXTE);
    dessinerStatut(polices, carte, r->statut);

    TypeUtilisateur *vendeur = rechercherParId(donnees->utilisateurs, r->idVendeur);
    if (vendeur != NULL)
        dessinerTexteCoupe(polices->texte,
                           TextFormat("%s, %s", vendeur->nomBoutique, vendeur->quartier),
                           x, carte.y + 50, carte.width - 32, COULEUR_TEXTE_GRIS);

    float y = carte.y + 80;
    for (TypeCelluleLigne *q = r->lignes; q != NULL; q = q->suivant) {
        dessinerTexte(polices->texte, TextFormat("%s x%d", q->donnee.nomProduit,
                                                 q->donnee.quantite), x, y, COULEUR_TEXTE);
        dessinerTexteDroite(polices->texte, texteMontant(q->donnee.prix * q->donnee.quantite),
                            droite, y, COULEUR_TEXTE);
        y += PAS_LIGNE_RESERVATION;
    }

    dessinerTexte(polices->bouton, TextFormat("Total %s TND", texteMontant(totalReservation(r))),
                  x, carte.y + carte.height - 46, COULEUR_TEXTE);
    if (r->statut == STATUT_ACTIVE)
        dessinerBouton(polices->bouton, zoneAnnulerReservation(carte), "Cancel",
                       COULEUR_ROUGE_CLAIR, COULEUR_ROUGE);
}

void dessinerEcranReservations(TypePolices *polices, TypeEcranReservations *ecran,
                               TypeDonnees *donnees)
{
    if (ecran->idChoisi != 0) {
        TypeReservation *r = rechercherReservation(donnees->reservations, ecran->idChoisi);
        if (r != NULL)
            dessinerConfirmation(polices, "Cancel this reservation?", texteCode(r->numero),
                                 "Yes, cancel");
        return;
    }

    dessinerTitre(polices, "My reservations");
    float total = hauteurTotale(donnees);
    if (total == 0) {
        dessinerTexte(polices->texte, "You have no reservations yet.", 244,
                      HAUT_LISTE_RESERVATIONS + 8, COULEUR_TEXTE_GRIS);
        return;
    }

    BeginScissorMode(zoneListeReservations.x - 20, zoneListeReservations.y,
                     zoneListeReservations.width + 40, zoneListeReservations.height);
    float avant = 0;
    for (TypeCelluleReservation *p = donnees->reservations; p != NULL; p = p->suivant) {
        TypeReservation *r = &p->donnee;
        if (estAMoi(r, donnees)) {
            dessinerCarteReservation(polices, zoneCarteReservation(ecran, r, avant, total), r,
                                     donnees);
            avant += hauteurCarteReservation(r) + ESPACE_CARTES;
        }
    }
    EndScissorMode();
}
