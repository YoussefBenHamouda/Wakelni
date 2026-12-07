#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "ui.h"
#include "produits.h"

#define POLICE_NORMALE "assets/fonts/Inter-Regular.ttf"
#define POLICE_GRASSE "assets/fonts/Inter-Bold.ttf"

int chargerPolices(TypePolices *polices)
{
    if (!FileExists(POLICE_NORMALE) || !FileExists(POLICE_GRASSE)) {
        printf("Erreur : police Inter introuvable dans assets/fonts/\n");
        return 0;
    }
    /* NULL, 0 : only the normal ASCII letters */
    polices->logo = LoadFontEx(POLICE_GRASSE, 28, NULL, 0);
    polices->accroche = LoadFontEx(POLICE_GRASSE, 64, NULL, 0);
    polices->titre = LoadFontEx(POLICE_GRASSE, 34, NULL, 0);
    polices->bouton = LoadFontEx(POLICE_GRASSE, 18, NULL, 0);
    polices->sousTitre = LoadFontEx(POLICE_NORMALE, 20, NULL, 0);
    polices->texte = LoadFontEx(POLICE_NORMALE, 16, NULL, 0);
    polices->titrePanneau = LoadFontEx(POLICE_GRASSE, 24, NULL, 0);
    polices->montant = LoadFontEx(POLICE_GRASSE, 30, NULL, 0);
    polices->petit = LoadFontEx(POLICE_GRASSE, 14, NULL, 0);
    polices->ligne = LoadFontEx(POLICE_NORMALE, 18, NULL, 0);
    return 1;
}

void dechargerPolices(TypePolices *polices)
{
    UnloadFont(polices->logo);
    UnloadFont(polices->accroche);
    UnloadFont(polices->titre);
    UnloadFont(polices->bouton);
    UnloadFont(polices->sousTitre);
    UnloadFont(polices->texte);
    UnloadFont(polices->titrePanneau);
    UnloadFont(polices->montant);
    UnloadFont(polices->petit);
    UnloadFont(polices->ligne);
}

/* raylib wants a ratio from 0 to 1, not a radius in pixels */
void dessinerArrondi(Rectangle r, float rayon, Color couleur)
{
    float petitCote = r.width;
    if (r.height < petitCote)
        petitCote = r.height;
    float ratio = rayon / (petitCote / 2);
    if (ratio > 1)
        ratio = 1;
    DrawRectangleRounded(r, ratio, 16, couleur);
}

/* raylib cannot blur: 3 almost transparent copies, each one bigger and lower */
void dessinerOmbre(Rectangle r, float rayon)
{
    Color ombre = { 0, 0, 0, 6 };
    for (int i = 1; i <= 3; i++) {
        Rectangle copie = { r.x - 2 * i, r.y + 2 * i, r.width + 4 * i, r.height + 2 * i };
        dessinerArrondi(copie, rayon + 2 * i, ombre);
    }
}

void dessinerCarte(Rectangle r)
{
    dessinerOmbre(r, 20);
    dessinerArrondi(r, 20, COULEUR_CARTE);
}

void dessinerTexte(Font police, const char *texte, float x, float y, Color couleur)
{
    Vector2 position = { x, y };
    DrawTextEx(police, texte, position, police.baseSize, 0, couleur);
}

void dessinerBouton(Font police, Rectangle r, const char *texte, Color fond, Color couleurTexte)
{
    if (CheckCollisionPointRec(GetMousePosition(), r))
        fond = ColorBrightness(fond, -0.1f);
    dessinerArrondi(r, r.height / 2, fond);

    Vector2 taille = MeasureTextEx(police, texte, police.baseSize, 0);
    float x = r.x + (r.width - taille.x) / 2;
    float y = r.y + (r.height - taille.y) / 2;
    dessinerTexte(police, texte, x, y, couleurTexte);
}

void dessinerTexteDansZone(Font police, Rectangle r, const char *affiche, int actif)
{
    /* too long for the box: skip letters from the left until the end fits */
    float largeurMax = r.width - 32;
    int debut = 0;
    while (MeasureTextEx(police, &affiche[debut], police.baseSize, 0).x > largeurMax)
        debut++;

    float largeur = MeasureTextEx(police, &affiche[debut], police.baseSize, 0).x;
    float x = r.x + 16;
    float y = r.y + (r.height - police.baseSize) / 2;
    dessinerTexte(police, &affiche[debut], x, y, COULEUR_TEXTE);

    if (actif)
        DrawRectangle(x + largeur + 1, y, 2, police.baseSize, COULEUR_TEXTE);
}

void dessinerZoneTexte(Font police, Rectangle r, const char *texte, int cache, int actif)
{
    char affiche[TAILLE_TEXTE_MAX + 1];
    int n = strlen(texte);

    if (cache) {
        for (int i = 0; i < n; i++)
            affiche[i] = '*';
        affiche[n] = '\0';
    } else {
        strcpy(affiche, texte);
    }

    if (actif) {
        Rectangle bordure = { r.x - 2, r.y - 2, r.width + 4, r.height + 4 };
        dessinerArrondi(bordure, 14, COULEUR_VERT);
    }
    dessinerArrondi(r, 12, COULEUR_FOND);
    dessinerTexteDansZone(police, r, affiche, actif);
}

/* the search box of Browse: white, round, with a grey hint while it is empty */
void dessinerZoneRecherche(Font police, Rectangle r, const char *texte, const char *indication,
                           int actif)
{
    if (actif) {
        Rectangle bordure = { r.x - 2, r.y - 2, r.width + 4, r.height + 4 };
        dessinerArrondi(bordure, bordure.height / 2, COULEUR_VERT);
    } else {
        dessinerCarte(r);
    }
    dessinerArrondi(r, r.height / 2, COULEUR_CARTE);
    if (strlen(texte) == 0 && !actif) {
        dessinerTexte(police, indication, r.x + 24, r.y + (r.height - police.baseSize) / 2,
                      COULEUR_TEXTE_GRIS);
        return;
    }
    dessinerTexteDansZone(police, (Rectangle){ r.x + 8, r.y, r.width - 16, r.height }, texte,
                          actif);
}


/* Several letters can arrive in the same frame, so read until 0 */
void saisirTexte(char *texte, int espacesPermis)
{
    int c = GetCharPressed();
    while (c != 0) {
        int n = strlen(texte);
        int permis = c > 32 && c <= 126;
        if (c == ' ' && espacesPermis)
            permis = 1;
        if (permis && n < TAILLE_TEXTE_MAX) {
            texte[n] = c;
            texte[n + 1] = '\0';
        }
        c = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && strlen(texte) > 0)
        texte[strlen(texte) - 1] = '\0';
}

void dessinerTexteDroite(Font police, const char *texte, float xDroite, float y, Color couleur)
{
    float largeur = MeasureTextEx(police, texte, police.baseSize, 0).x;
    dessinerTexte(police, texte, xDroite - largeur, y, couleur);
}

/* a pill is as wide as its text, plus 16 px on each side */
float largeurPastille(Font police, const char *texte)
{
    return MeasureTextEx(police, texte, police.baseSize, 0).x + 32;
}

int boutonClique(Rectangle r)
{
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
           && CheckCollisionPointRec(GetMousePosition(), r);
}

/* a click on a box chooses it, Tab goes to the next one (from AUCUN_CHAMP, the first) */
int choisirChamp(Rectangle zones[], int nbZones, int actif)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        for (int i = 0; i < nbZones; i++)
            if (CheckCollisionPointRec(GetMousePosition(), zones[i]))
                actif = i;
    }
    if (IsKeyPressed(KEY_TAB))
        actif = (actif + 1) % nbZones;
    return actif;
}

Rectangle zoneMenu(int i)
{
    return (Rectangle){ 16, 85 + 48 * i, 188, 40 };
}

Rectangle zoneDeconnexion(void)
{
    return (Rectangle){ 16, 656, 188, 40 };
}

void dessinerMenu(TypePolices *polices, const char *elements[], int nbElements, int choisi,
                  const char *nom)
{
    DrawRectangle(0, 0, 220, HAUTEUR_FENETRE, COULEUR_VERT_FONCE);
    dessinerTexte(polices->logo, "Wakelni", 32, 22, WHITE);

    for (int i = 0; i < nbElements; i++) {
        Rectangle r = zoneMenu(i);
        Color couleur = COULEUR_VERT_CLAIR;
        if (i == choisi) {
            dessinerArrondi(r, 12, WHITE);
            couleur = COULEUR_VERT_FONCE;
        }
        dessinerTexte(polices->bouton, elements[i], r.x + 16, r.y + 9, couleur);
    }

    dessinerTexte(polices->texte, nom, 16, 628, COULEUR_VERT_CLAIR);
    dessinerBouton(polices->bouton, zoneDeconnexion(), "Log out", COULEUR_VERT, WHITE);
}

/* returns the number of the clicked line, CLIC_DECONNEXION or AUCUN_CLIC */
int menuClique(int nbElements)
{
    for (int i = 0; i < nbElements; i++)
        if (boutonClique(zoneMenu(i)))
            return i;
    if (boutonClique(zoneDeconnexion()))
        return CLIC_DECONNEXION;
    return AUCUN_CLIC;
}

Color couleurCategorie(int categorie)
{
    switch (categorie) {
    case CATEGORIE_BOULANGERIE: return (Color){ 245, 226, 199, 255 };
    case CATEGORIE_LAITIER: return (Color){ 221, 231, 245, 255 };
    case CATEGORIE_PRIMEURS: return (Color){ 217, 242, 229, 255 };
    case CATEGORIE_PLATS: return (Color){ 249, 221, 229, 255 };
    default: return (Color){ 230, 224, 245, 255 };
    }
}

/* 1600 millimes -> "1.600" */
const char *texteMontant(int millimes)
{
    return TextFormat("%d.%03d", millimes / 1000, millimes % 1000);
}

/* for lists that scroll: a button hidden outside the visible zone cannot be clicked */
int boutonCliqueDansZone(Rectangle r, Rectangle zone)
{
    return boutonClique(r) && CheckCollisionPointRec(GetMousePosition(), zone);
}

/* decalage = how many pixels of the list are hidden above the zone */
float defiler(Rectangle zone, float decalage, float hauteurContenu)
{
    if (CheckCollisionPointRec(GetMousePosition(), zone))
        decalage -= GetMouseWheelMove() * 40;
    float maximum = hauteurContenu - zone.height;
    if (decalage > maximum)
        decalage = maximum;
    if (decalage < 0)
        decalage = 0;
    return decalage;
}

void dessinerTitre(TypePolices *polices, const char *titre)
{
    dessinerTexte(polices->titre, titre, 244, 28, COULEUR_TEXTE);
}

Rectangle zoneOui(void)
{
    return (Rectangle){ 352, 352, 200, 40 };
}

Rectangle zoneNon(void)
{
    return (Rectangle){ 568, 352, 200, 40 };
}

/* a confirmation takes the place of the main area, there is no pop-up window */
void dessinerConfirmation(TypePolices *polices, const char *question, const char *detail,
                          const char *texteOui)
{
    dessinerCarte((Rectangle){ 320, 240, 560, 184 });
    dessinerTexte(polices->bouton, question, 352, 272, COULEUR_TEXTE);
    dessinerTexte(polices->texte, detail, 352, 304, COULEUR_TEXTE_GRIS);
    dessinerBouton(polices->bouton, zoneOui(), texteOui, COULEUR_ROUGE_CLAIR, COULEUR_ROUGE);
    dessinerBouton(polices->bouton, zoneNon(), "No, go back", COULEUR_VERT_CLAIR,
                   COULEUR_TEXTE_VERT);
}

int gererConfirmation(void)
{
    if (boutonClique(zoneOui()))
        return CONFIRMATION_OUI;
    if (boutonClique(zoneNon()))
        return CONFIRMATION_NON;
    return CONFIRMATION_ATTENTE;
}

/* text too long for its place: cut the end and add "..." */
void dessinerTexteCoupe(Font police, const char *texte, float x, float y, float largeurMax,
                        Color couleur)
{
    char coupe[2 * TAILLE_TEXTE_MAX + 8];
    strcpy(coupe, texte);
    if (MeasureTextEx(police, coupe, police.baseSize, 0).x <= largeurMax) {
        dessinerTexte(police, coupe, x, y, couleur);
        return;
    }
    int n = strlen(coupe);
    do {
        n--;
        strcpy(&coupe[n], "...");
    } while (n > 0 && MeasureTextEx(police, coupe, police.baseSize, 0).x > largeurMax);
    dessinerTexte(police, coupe, x, y, couleur);
}
