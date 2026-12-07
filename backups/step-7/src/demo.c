#include <stdio.h>
#include <string.h>
#include <time.h>
#include "raylib.h"
#include "utilisateurs.h"
#include "produits.h"
#include "reservations.h"

#define NB_VENDEURS 4
#define NB_ACHETEURS 2
#define NB_EXEMPLES 30
#define MOT_DE_PASSE_DEMO "demo"

typedef struct {
    const char *nomUtilisateur;
    const char *nomBoutique;
    const char *quartier;
    int typeBoutique;
} TypeVendeurDemo;

/* minutes = time left before expiry, counted from the moment demo.exe is run */
typedef struct {
    int idVendeur;
    const char *nom;
    int categorie;
    int prixOriginal;
    int prixAffiche;
    int quantite;
    int minutes;
    int remiseAuto;
} TypeExemple;

TypeVendeurDemo vendeurs[NB_VENDEURS] = {
    { "seller1", "Sample Bakery", "Bardo", BOUTIQUE_BOULANGERIE },
    { "seller2", "Sample Shop", "Manar", BOUTIQUE_EPICERIE },
    { "seller3", "Sample Market", "Marsa", BOUTIQUE_SUPERMARCHE },
    { "seller4", "Corner Bakery", "Ariana", BOUTIQUE_BOULANGERIE }
};

const char *acheteurs[NB_ACHETEURS] = { "buyer1", "buyer2" };

TypeExemple exemples[NB_EXEMPLES] = {
    { 1, "Baguettes, pack of 3", CATEGORIE_BOULANGERIE, 1500, 1500, 5, 110, 1 },
    { 1, "Croissants, box of 4", CATEGORIE_BOULANGERIE, 6000, 4000, 3, 300, 1 },
    { 1, "Brioche", CATEGORIE_BOULANGERIE, 3500, 3000, 4, 1000, 1 },
    { 1, "Whole wheat bread", CATEGORIE_BOULANGERIE, 1200, 1000, 6, 1500, 1 },
    { 1, "Chocolate cake", CATEGORIE_BOULANGERIE, 18000, 12000, 1, 2200, 1 },
    { 1, "Pain au chocolat x6", CATEGORIE_BOULANGERIE, 7200, 7200, 2, 50, 0 },
    { 1, "Day-old cookies", CATEGORIE_BOULANGERIE, 2000, 0, 10, 600, 0 },
    { 1, "Old sandwich bread", CATEGORIE_BOULANGERIE, 1300, 1000, 3, -120, 1 },
    { 2, "Vegetable basket", CATEGORIE_PRIMEURS, 9000, 5000, 4, 2880, 1 },
    { 2, "Ripe bananas, 1 kg", CATEGORIE_PRIMEURS, 4500, 3500, 6, 400, 1 },
    { 2, "Strawberries, 500 g", CATEGORIE_PRIMEURS, 6500, 5000, 5, 200, 1 },
    { 2, "Salad mix", CATEGORIE_PRIMEURS, 2500, 2000, 8, 90, 1 },
    { 2, "Tomatoes, 2 kg", CATEGORIE_PRIMEURS, 3800, 3800, 0, 1800, 1 },
    { 2, "Couscous, 1 kg", CATEGORIE_EPICERIE, 3200, 2800, 12, 4300, 1 },
    { 2, "Canned tuna x3", CATEGORIE_EPICERIE, 8400, 7000, 6, 7000, 0 },
    { 2, "Harissa jar", CATEGORIE_EPICERIE, 2900, 2500, 9, 3000, 1 },
    { 3, "Yogurt, pack of 6", CATEGORIE_LAITIER, 5400, 4000, 8, 1200, 1 },
    { 3, "Fresh milk, 1 L", CATEGORIE_LAITIER, 1400, 1350, 15, 700, 1 },
    { 3, "Ricotta", CATEGORIE_LAITIER, 3900, 3000, 4, 160, 1 },
    { 3, "Butter, 200 g", CATEGORIE_LAITIER, 4200, 4200, 7, 2500, 1 },
    { 3, "Cheese platter", CATEGORIE_LAITIER, 15000, 11000, 2, 330, 1 },
    { 3, "Chicken couscous", CATEGORIE_PLATS, 12000, 9000, 3, 240, 1 },
    { 3, "Lasagna tray", CATEGORIE_PLATS, 16000, 12500, 2, 500, 1 },
    { 3, "Lablabi bowls x2", CATEGORIE_PLATS, 7000, 6000, 5, 100, 1 },
    { 3, "Ojja for two", CATEGORIE_PLATS, 9500, 9500, 3, 45, 0 },
    { 3, "Pasta, 500 g x4", CATEGORIE_EPICERIE, 6000, 5200, 10, 9000, 1 },
    { 4, "Bambalouni x5", CATEGORIE_BOULANGERIE, 3000, 2500, 6, 80, 1 },
    { 4, "Makroudh box", CATEGORIE_BOULANGERIE, 10000, 8000, 3, 1400, 1 },
    { 4, "Tabouna bread x2", CATEGORIE_BOULANGERIE, 1600, 1600, 8, 360, 1 },
    { 4, "Mini pizzas x4", CATEGORIE_PLATS, 8800, 7000, 4, 150, 1 }
};

TypeCelluleUtilisateur *creerUtilisateurs(void)
{
    TypeCelluleUtilisateur *L = NULL;
    TypeUtilisateur u;
    for (int i = 0; i < NB_VENDEURS + NB_ACHETEURS; i++) {
        u.id = i + 1;
        u.hachage = hacher(MOT_DE_PASSE_DEMO);
        remisesParDefaut(&u.remises);
        if (i < NB_VENDEURS) {
            u.role = ROLE_VENDEUR;
            strcpy(u.nomUtilisateur, vendeurs[i].nomUtilisateur);
            strcpy(u.nomBoutique, vendeurs[i].nomBoutique);
            strcpy(u.quartier, vendeurs[i].quartier);
            u.typeBoutique = vendeurs[i].typeBoutique;
        } else {
            u.role = ROLE_ACHETEUR;
            strcpy(u.nomUtilisateur, acheteurs[i - NB_VENDEURS]);
            u.nomBoutique[0] = '\0';
            u.quartier[0] = '\0';
            u.typeBoutique = 0;
        }
        L = insererUtilisateur(L, u);
    }
    return L;
}

TypeCelluleProduit *creerProduits(void)
{
    TypeCelluleProduit *L = NULL;
    TypeProduit p;
    /* expiry on a whole minute, like the dates typed in the product form */
    time_t maintenant = time(NULL) / 60 * 60;
    for (int i = 0; i < NB_EXEMPLES; i++) {
        p.id = i + 1;
        p.idVendeur = exemples[i].idVendeur;
        strcpy(p.nom, exemples[i].nom);
        p.categorie = exemples[i].categorie;
        p.prixOriginal = exemples[i].prixOriginal;
        p.prixAffiche = exemples[i].prixAffiche;
        p.quantite = exemples[i].quantite;
        p.expiration = maintenant + exemples[i].minutes * 60;
        p.remiseAuto = exemples[i].remiseAuto;
        L = insererProduit(L, p);
    }
    return L;
}

int main()
{
    MakeDirectory("data");
    TypeCelluleUtilisateur *utilisateurs = creerUtilisateurs();
    TypeCelluleProduit *produits = creerProduits();

    int correct = sauvegarderUtilisateurs(utilisateurs) && sauvegarderProduits(produits)
                  && sauvegarderReservations(NULL);

    libererUtilisateurs(&utilisateurs);
    libererProduits(&produits);
    if (!correct)
        return 1;
    printf("Demo data written in data/: %d users (password \"%s\"), %d products, "
           "no reservation.\n", NB_VENDEURS + NB_ACHETEURS, MOT_DE_PASSE_DEMO, NB_EXEMPLES);
    return 0;
}
