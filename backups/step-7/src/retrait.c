#include "raylib.h"
#include "ui.h"
#include "retrait.h"

#define X_PANNEAU 1004
#define LARGEUR_PANNEAU 252
#define HAUT_LIGNES 256
#define PAS_LIGNE_RETRAIT 30
#define HAUTEUR_LIGNES_MAX 240

Rectangle zoneCode = { X_PANNEAU, 88, LARGEUR_PANNEAU, 48 };
Rectangle zoneTrouver = { X_PANNEAU, 152, LARGEUR_PANNEAU, 40 };

void initialiserPanneauRetrait(TypePanneauRetrait *panneau)
{
    panneau->code[0] = '\0';
    panneau->champActif = AUCUN_CHAMP;
    panneau->idReservation = 0;
    panneau->erreur = NULL;
    panneau->decalage = 0;
}

/* the reservation found, or NULL if there is none or it is no longer active */
TypeReservation *reservationTrouvee(TypePanneauRetrait *panneau, TypeDonnees *donnees)
{
    TypeReservation *r = rechercherReservation(donnees->reservations, panneau->idReservation);
    if (r == NULL || r->statut != STATUT_ACTIVE)
        return NULL;
    return r;
}

/* the lines scroll when there are many; below them come the total and the two buttons */
Rectangle zoneLignesRetrait(TypeReservation *r)
{
    float hauteur = r->nbLignes * PAS_LIGNE_RETRAIT;
    if (hauteur > HAUTEUR_LIGNES_MAX)
        hauteur = HAUTEUR_LIGNES_MAX;
    return (Rectangle){ X_PANNEAU + 16, HAUT_LIGNES, LARGEUR_PANNEAU - 32, hauteur };
}

Rectangle zoneConfirmerRetrait(TypeReservation *r)
{
    Rectangle lignes = zoneLignesRetrait(r);
    return (Rectangle){ X_PANNEAU + 16, lignes.y + lignes.height + 44, LARGEUR_PANNEAU - 32, 40 };
}

Rectangle zoneAnnulerRetrait(TypeReservation *r)
{
    Rectangle confirmer = zoneConfirmerRetrait(r);
    return (Rectangle){ confirmer.x, confirmer.y + 52, confirmer.width, 40 };
}

void trouver(TypePanneauRetrait *panneau, TypeDonnees *donnees)
{
    TypeReservation *r = rechercherCodeActif(donnees->reservations, donnees->connecte->id,
                                             panneau->code);
    panneau->decalage = 0;
    if (r == NULL) {
        panneau->idReservation = 0;
        panneau->erreur = "No active reservation with this code.";
    } else {
        panneau->idReservation = r->id;
        panneau->erreur = NULL;
    }
}

int gererPanneauRetrait(TypePanneauRetrait *panneau, TypeDonnees *donnees)
{
    Rectangle zones[1] = { zoneCode };
    panneau->champActif = choisirChamp(zones, 1, panneau->champActif);
    if (panneau->champActif != AUCUN_CHAMP)
        saisirTexte(panneau->code, 0);
    if (boutonClique(zoneTrouver) || IsKeyPressed(KEY_ENTER))
        trouver(panneau, donnees);

    TypeReservation *r = reservationTrouvee(panneau, donnees);
    if (r == NULL)
        return RETRAIT_RIEN;
    panneau->decalage = defiler(zoneLignesRetrait(r), panneau->decalage,
                                r->nbLignes * PAS_LIGNE_RETRAIT);
    if (boutonClique(zoneConfirmerRetrait(r))) {
        r->statut = STATUT_RETIREE;
        sauvegarderReservations(donnees->reservations);
        initialiserPanneauRetrait(panneau);
    } else if (boutonClique(zoneAnnulerRetrait(r)))
        return RETRAIT_DEMANDE_ANNULATION;
    return RETRAIT_RIEN;
}

void dessinerReservationTrouvee(TypePolices *polices, TypePanneauRetrait *panneau,
                                TypeReservation *r, TypeDonnees *donnees)
{
    Rectangle lignes = zoneLignesRetrait(r);
    Rectangle annuler = zoneAnnulerRetrait(r);
    float droite = lignes.x + lignes.width;

    dessinerArrondi((Rectangle){ X_PANNEAU, 208, LARGEUR_PANNEAU, annuler.y + 56 - 208 }, 20,
                    COULEUR_FOND);
    TypeUtilisateur *acheteur = rechercherParId(donnees->utilisateurs, r->idAcheteur);
    if (acheteur != NULL)
        dessinerTexteCoupe(polices->bouton, acheteur->nomUtilisateur, lignes.x, 224,
                           lignes.width, COULEUR_TEXTE);

    BeginScissorMode(lignes.x, lignes.y, lignes.width, lignes.height);
    float y = lignes.y - panneau->decalage;
    for (TypeCelluleLigne *q = r->lignes; q != NULL; q = q->suivant) {
        dessinerTexteCoupe(polices->ligne,
                           TextFormat("%s x%d", q->donnee.nomProduit, q->donnee.quantite),
                           lignes.x, y, 150, COULEUR_TEXTE);
        dessinerTexteDroite(polices->bouton, texteMontant(q->donnee.prix * q->donnee.quantite),
                            droite, y, COULEUR_TEXTE);
        y += PAS_LIGNE_RETRAIT;
    }
    EndScissorMode();

    float yTotal = lignes.y + lignes.height + 10;
    dessinerTexte(polices->ligne, "Total", lignes.x, yTotal, COULEUR_TEXTE);
    dessinerTexteDroite(polices->bouton, TextFormat("%s TND", texteMontant(totalReservation(r))),
                        droite, yTotal, COULEUR_TEXTE);
    dessinerBouton(polices->bouton, zoneConfirmerRetrait(r), "Confirm pickup", COULEUR_VERT, WHITE);
    dessinerBouton(polices->bouton, annuler, "Cancel reservation", COULEUR_ROUGE_CLAIR,
                   COULEUR_ROUGE);
}

void dessinerPanneauRetrait(TypePolices *polices, TypePanneauRetrait *panneau,
                            TypeDonnees *donnees)
{
    DrawRectangle(980, 0, 300, HAUTEUR_FENETRE, COULEUR_CARTE);
    dessinerTexte(polices->titrePanneau, "Confirm a pickup", X_PANNEAU, 26, COULEUR_TEXTE);
    dessinerTexte(polices->texte, "Pickup code", X_PANNEAU, 64, COULEUR_TEXTE_GRIS);
    dessinerZoneTexte(polices->ligne, zoneCode, panneau->code, 0, panneau->champActif == 0);
    dessinerBouton(polices->bouton, zoneTrouver, "Find", COULEUR_VERT, WHITE);

    if (panneau->erreur != NULL)
        dessinerTexte(polices->texte, panneau->erreur, X_PANNEAU, 204, COULEUR_ROUGE);

    TypeReservation *r = reservationTrouvee(panneau, donnees);
    if (r != NULL)
        dessinerReservationTrouvee(polices, panneau, r, donnees);
}
