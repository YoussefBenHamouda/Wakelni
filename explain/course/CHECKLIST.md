# Course checklist

Ticked = the page exists, the code lines of that item are shown and explained, and, for a
function, its card says what it receives, returns, who calls it and why.

## texte.html
- [x] file `src/texte.h` (every non-empty line, 12 lines)
  - [x] constant `TAILLE_TEXTE_MAX`
- [x] file `src/texte.c` (every non-empty line, 78 lines)
  - [x] function `lireEntier`
  - [x] function `lirePrix`
  - [x] function `minuscule`
  - [x] function `contientSansCasse`
  - [x] function `egalSansCasse`

## dates.html
- [x] file `src/dates.h` (every non-empty line, 16 lines)
  - [x] constant `DATE_CORRECTE`
  - [x] constant `DATE_MAL_ECRITE`
  - [x] constant `DATE_IMPOSSIBLE`
- [x] file `src/dates.c` (every non-empty line, 98 lines)
  - [x] function `lireChiffres`
  - [x] function `estBissextile`
  - [x] function `joursDansMois`
  - [x] function `verifierDate`
  - [x] function `verifierHeure`
  - [x] function `creerDate`
  - [x] function `ecrireDate`
  - [x] function `texteTempsRestant`

## produits.html
- [x] file `src/produits.h` (every non-empty line, 43 lines)
  - [x] constant `CATEGORIE_BOULANGERIE`
  - [x] constant `CATEGORIE_LAITIER`
  - [x] constant `CATEGORIE_PRIMEURS`
  - [x] constant `CATEGORIE_PLATS`
  - [x] constant `CATEGORIE_EPICERIE`
  - [x] constant `NB_CATEGORIES`
  - [x] struct `TypeProduit`
  - [x] struct `TypeCelluleProduit`
- [x] file `src/produits.c` (every non-empty line, 104 lines)
  - [x] constant `FICHIER_PRODUITS`
  - [x] function `nomCategorie`
  - [x] function `insererProduit`
  - [x] function `rechercherProduit`
  - [x] function `supprimerProduit`
  - [x] function `nouvelIdProduit`
  - [x] function `libererProduits`
  - [x] function `sauvegarderProduits`
  - [x] function `chargerProduits`

## prix.html
- [x] file `src/prix.h` (every non-empty line, 19 lines)
  - [x] constant `NB_PALIERS`
  - [x] struct `TypeRemises`
- [x] file `src/prix.c` (every non-empty line, 32 lines)
  - [x] function `remisesParDefaut`
  - [x] function `prixActuel`
  - [x] function `pourcentageReduction`

## utilisateurs.html
- [x] file `src/utilisateurs.h` (every non-empty line, 41 lines)
  - [x] constant `ROLE_ACHETEUR`
  - [x] constant `ROLE_VENDEUR`
  - [x] constant `BOUTIQUE_BOULANGERIE`
  - [x] constant `BOUTIQUE_EPICERIE`
  - [x] constant `BOUTIQUE_SUPERMARCHE`
  - [x] struct `TypeUtilisateur`
  - [x] struct `TypeCelluleUtilisateur`
- [x] file `src/utilisateurs.c` (every non-empty line, 97 lines)
  - [x] constant `FICHIER_UTILISATEURS`
  - [x] function `hacher`
  - [x] function `insererUtilisateur`
  - [x] function `rechercherParNom`
  - [x] function `rechercherParId`
  - [x] function `nouvelIdUtilisateur`
  - [x] function `libererUtilisateurs`
  - [x] function `sauvegarderUtilisateurs`
  - [x] function `chargerUtilisateurs`

## reservations.html
- [x] file `src/reservations.h` (every non-empty line, 63 lines)
  - [x] constant `STATUT_ACTIVE`
  - [x] constant `STATUT_RETIREE`
  - [x] constant `STATUT_ANNULEE`
  - [x] constant `STATUT_EXPIREE`
  - [x] constant `NUMERO_CODE_MAX`
  - [x] struct `TypeLigne`
  - [x] struct `TypeCelluleLigne`
  - [x] struct `TypeReservation`
  - [x] struct `TypeCelluleReservation`
- [x] file `src/reservations.c` (every non-empty line, 211 lines)
  - [x] constant `FICHIER_RESERVATIONS`
  - [x] function `insererLigne`
  - [x] function `libererLignes`
  - [x] function `totalReservation`
  - [x] function `texteCode`
  - [x] function `insererReservation`
  - [x] function `nouvelIdReservation`
  - [x] function `numeroActif`
  - [x] function `prochainNumero`
  - [x] function `rechercherReservation`
  - [x] function `rechercherCodeActif`
  - [x] function `produitReserve`
  - [x] function `annulerReservation`
  - [x] function `verifierExpirations`
  - [x] function `libererReservations`
  - [x] function `sauvegarderReservations`
  - [x] function `chargerReservations`

## donnees.html
- [x] file `src/donnees.h` (every non-empty line, 19 lines)
  - [x] struct `TypeDonnees`
- [x] file `src/donnees.c` (every non-empty line, 21 lines)
  - [x] function `prixDuProduit`
  - [x] function `mettreAJourExpirations`

## panier.html
- [x] file `src/panier.h` (every non-empty line, 24 lines)
  - [x] struct `TypeArticle`
  - [x] struct `TypeCelluleArticle`
- [x] file `src/panier.c` (every non-empty line, 138 lines)
  - [x] function `insererArticle`
  - [x] function `rechercherArticle`
  - [x] function `supprimerArticle`
  - [x] function `libererPanier`
  - [x] function `produitIndisponible`
  - [x] function `vendeurDejaTraite`
  - [x] function `creerReservation`
  - [x] function `reserverPanier`

## ui.html
- [x] file `src/ui.h` (every non-empty line, 82 lines)
  - [x] constant `LARGEUR_FENETRE`
  - [x] constant `HAUTEUR_FENETRE`
  - [x] constant `COULEUR_VERT`
  - [x] constant `COULEUR_VERT_FONCE`
  - [x] constant `COULEUR_VERT_CLAIR`
  - [x] constant `COULEUR_TEXTE_VERT`
  - [x] constant `COULEUR_FOND`
  - [x] constant `COULEUR_CARTE`
  - [x] constant `COULEUR_TEXTE`
  - [x] constant `COULEUR_TEXTE_GRIS`
  - [x] constant `COULEUR_ROUGE`
  - [x] constant `COULEUR_ROUGE_CLAIR`
  - [x] constant `COULEUR_ORANGE`
  - [x] constant `COULEUR_ORANGE_CLAIR`
  - [x] constant `ECRAN_CONNEXION`
  - [x] constant `ECRAN_INSCRIPTION`
  - [x] constant `ECRAN_STOCK`
  - [x] constant `ECRAN_REGLAGES`
  - [x] constant `ECRAN_CATALOGUE`
  - [x] constant `ECRAN_RESERVATIONS`
  - [x] constant `CONFIRMATION_OUI`
  - [x] constant `CONFIRMATION_NON`
  - [x] constant `CONFIRMATION_ATTENTE`
  - [x] constant `AUCUN_CHAMP`
  - [x] constant `AUCUN_CLIC`
  - [x] constant `CLIC_DECONNEXION`
  - [x] struct `TypePolices`
- [x] file `src/ui.c` (every non-empty line, 328 lines)
  - [x] constant `POLICE_NORMALE`
  - [x] constant `POLICE_GRASSE`
  - [x] function `chargerPolices`
  - [x] function `dechargerPolices`
  - [x] function `dessinerArrondi`
  - [x] function `dessinerOmbre`
  - [x] function `dessinerCarte`
  - [x] function `dessinerTexte`
  - [x] function `dessinerBouton`
  - [x] function `dessinerTexteDansZone`
  - [x] function `dessinerZoneTexte`
  - [x] function `dessinerZoneRecherche`
  - [x] function `saisirTexte`
  - [x] function `dessinerTexteDroite`
  - [x] function `largeurPastille`
  - [x] function `boutonClique`
  - [x] function `choisirChamp`
  - [x] function `zoneMenu`
  - [x] function `zoneDeconnexion`
  - [x] function `dessinerMenu`
  - [x] function `menuClique`
  - [x] function `couleurCategorie`
  - [x] function `texteMontant`
  - [x] function `boutonCliqueDansZone`
  - [x] function `defiler`
  - [x] function `dessinerTitre`
  - [x] function `zoneOui`
  - [x] function `zoneNon`
  - [x] function `dessinerConfirmation`
  - [x] function `gererConfirmation`
  - [x] function `dessinerTexteCoupe`

## main.html
- [x] file `src/main.c` (every non-empty line, 191 lines)
  - [x] constant `SECONDES_ENTRE_VERIFICATIONS`
  - [x] constant `NB_ELEMENTS_MENU`
  - [x] global `menuVendeur`
  - [x] global `ecransVendeur`
  - [x] global `menuAcheteur`
  - [x] global `ecransAcheteur`
  - [x] struct `TypeEcrans`
  - [x] function `gererMenuPrincipal`
  - [x] function `dessinerMenuPrincipal`
  - [x] function `gererEspace`
  - [x] function `ouvrirEcran`
  - [x] function `fermerSession`
  - [x] function `dessinerEspace`
  - [x] function `main`

## connexion.html
- [x] file `src/connexion.h` (every non-empty line, 25 lines)
  - [x] struct `TypeEcranConnexion`
- [x] file `src/connexion.c` (every non-empty line, 100 lines)
  - [x] constant `CHAMP_NOM`
  - [x] constant `CHAMP_MOT_DE_PASSE`
  - [x] constant `NB_CHAMPS`
  - [x] function `initialiserEcranConnexion`
  - [x] function `seConnecter`
  - [x] function `gererEcranConnexion`
  - [x] function `dessinerPresentation`
  - [x] function `dessinerEcranConnexion`

## inscription.html
- [x] file `src/inscription.h` (every non-empty line, 23 lines)
  - [x] constant `NB_CHAMPS_INSCRIPTION`
  - [x] struct `TypeEcranInscription`
- [x] file `src/inscription.c` (every non-empty line, 210 lines)
  - [x] constant `CHAMP_NOM`
  - [x] constant `CHAMP_MOT_DE_PASSE`
  - [x] constant `CHAMP_BOUTIQUE`
  - [x] constant `CHAMP_QUARTIER`
  - [x] constant `X_CHAMP`
  - [x] constant `LARGEUR_CHAMP`
  - [x] global `nomsRoles`
  - [x] global `nomsTypesBoutique`
  - [x] global `etiquettesInscription`
  - [x] function `initialiserEcranInscription`
  - [x] function `nbChampsVisibles`
  - [x] function `hautCarte`
  - [x] function `hauteurCarte`
  - [x] function `zoneChampInscription`
  - [x] function `zonePastille`
  - [x] function `zoneBoutonCreer`
  - [x] function `zoneBoutonRetour`
  - [x] function `verifierInscription`
  - [x] function `creerCompte`
  - [x] function `gererEcranInscription`
  - [x] function `dessinerPastilles`
  - [x] function `dessinerEcranInscription`

## stock.html
- [x] file `src/stock.h` (every non-empty line, 28 lines)
  - [x] constant `MODE_LISTE`
  - [x] constant `MODE_FORMULAIRE`
  - [x] constant `MODE_SUPPRESSION`
  - [x] constant `MODE_ANNULATION`
  - [x] struct `TypeEcranStock`
- [x] file `src/stock.c` (every non-empty line, 202 lines)
  - [x] constant `HAUT_LISTE`
  - [x] constant `PAS_LIGNE`
  - [x] global `zoneListeStock`
  - [x] function `initialiserEcranStock`
  - [x] function `zoneAjouter`
  - [x] function `zoneLigne`
  - [x] function `zoneModifier`
  - [x] function `zoneSupprimer`
  - [x] function `compterProduitsVendeur`
  - [x] function `gererListe`
  - [x] function `gererSuppression`
  - [x] function `gererAnnulation`
  - [x] function `gererEcranStock`
  - [x] function `dessinerLigneStock`
  - [x] function `dessinerListe`
  - [x] function `dessinerEcranStock`

## formulaire.html
- [x] file `src/formulaire.h` (every non-empty line, 29 lines)
  - [x] constant `NB_CHAMPS_FORMULAIRE`
  - [x] constant `FORMULAIRE_OUVERT`
  - [x] constant `FORMULAIRE_FERME`
  - [x] struct `TypeFormulaire`
- [x] file `src/formulaire.c` (every non-empty line, 218 lines)
  - [x] constant `CHAMP_NOM`
  - [x] constant `CHAMP_PRIX_ORIGINAL`
  - [x] constant `CHAMP_PRIX_AFFICHE`
  - [x] constant `CHAMP_QUANTITE`
  - [x] constant `CHAMP_DATE`
  - [x] constant `CHAMP_HEURE`
  - [x] global `etiquettesFormulaire`
  - [x] global `zonesFormulaire`
  - [x] global `textesRemise`
  - [x] function `ouvrirFormulaire`
  - [x] function `zonePastilleFormulaire`
  - [x] function `zoneEnregistrer`
  - [x] function `zoneAnnuler`
  - [x] function `verifierFormulaire`
  - [x] function `enregistrerProduit`
  - [x] function `gererFormulaire`
  - [x] function `dessinerPastilleChoix`
  - [x] function `dessinerFormulaire`

## reglages.html
- [x] file `src/reglages.h` (every non-empty line, 20 lines)
  - [x] constant `NB_CHAMPS_REGLAGES`
  - [x] struct `TypeEcranReglages`
- [x] file `src/reglages.c` (every non-empty line, 117 lines)
  - [x] global `nomsPaliers`
  - [x] function `initialiserEcranReglages`
  - [x] function `xCartePalier`
  - [x] function `zoneChampReglages`
  - [x] function `zoneEnregistrerReglages`
  - [x] function `zoneDefaut`
  - [x] function `verifierReglages`
  - [x] function `gererEcranReglages`
  - [x] function `dessinerEcranReglages`

## catalogue.html
- [x] file `src/catalogue.h` (every non-empty line, 34 lines)
  - [x] constant `TOUTES_CATEGORIES`
  - [x] struct `TypeCelluleTri`
  - [x] struct `TypeEcranCatalogue`
- [x] file `src/catalogue.c` (every non-empty line, 238 lines)
  - [x] constant `HAUT_CARTES`
  - [x] constant `LARGEUR_CARTE`
  - [x] constant `HAUTEUR_CARTE`
  - [x] constant `PAS_COLONNE`
  - [x] constant `PAS_RANGEE`
  - [x] global `zoneCartes`
  - [x] global `zoneRecherche`
  - [x] function `initialiserEcranCatalogue`
  - [x] function `insererTrie`
  - [x] function `libererListeTri`
  - [x] function `produitVisible`
  - [x] function `reconstruireListe`
  - [x] function `compterCartes`
  - [x] function `nomPastille`
  - [x] function `zonePastilleCategorie`
  - [x] function `zoneCarte`
  - [x] function `zoneAjouterCarte`
  - [x] function `gererEcranCatalogue`
  - [x] function `dessinerBadge`
  - [x] function `dessinerCarteProduit`
  - [x] function `dessinerEcranCatalogue`

## panneaupanier.html
- [x] file `src/panneaupanier.h` (every non-empty line, 23 lines)
  - [x] struct `TypePanneauPanier`
- [x] file `src/panneaupanier.c` (every non-empty line, 186 lines)
  - [x] constant `X_PANNEAU`
  - [x] constant `LARGEUR_PANNEAU`
  - [x] constant `PAS_ARTICLE`
  - [x] global `zoneArticles`
  - [x] function `initialiserPanneauPanier`
  - [x] function `viderPanneauPanier`
  - [x] function `montrerErreur`
  - [x] function `ajouterAuPanier`
  - [x] function `zoneArticle`
  - [x] function `zoneMoins`
  - [x] function `zonePlus`
  - [x] function `zoneRetirer`
  - [x] function `zoneReserver`
  - [x] function `compterArticles`
  - [x] function `reserver`
  - [x] function `gererPanneauPanier`
  - [x] function `dessinerArticle`
  - [x] function `dessinerPanneauPanier`

## retrait.html
- [x] file `src/retrait.h` (every non-empty line, 24 lines)
  - [x] constant `RETRAIT_RIEN`
  - [x] constant `RETRAIT_DEMANDE_ANNULATION`
  - [x] struct `TypePanneauRetrait`
- [x] file `src/retrait.c` (every non-empty line, 140 lines)
  - [x] constant `X_PANNEAU`
  - [x] constant `LARGEUR_PANNEAU`
  - [x] constant `HAUT_LIGNES`
  - [x] constant `PAS_LIGNE_RETRAIT`
  - [x] constant `HAUTEUR_LIGNES_MAX`
  - [x] global `zoneCode`
  - [x] global `zoneTrouver`
  - [x] function `initialiserPanneauRetrait`
  - [x] function `reservationTrouvee`
  - [x] function `zoneLignesRetrait`
  - [x] function `zoneConfirmerRetrait`
  - [x] function `zoneAnnulerRetrait`
  - [x] function `trouver`
  - [x] function `gererPanneauRetrait`
  - [x] function `dessinerReservationTrouvee`
  - [x] function `dessinerPanneauRetrait`

## mesreservations.html
- [x] file `src/mesreservations.h` (every non-empty line, 18 lines)
  - [x] struct `TypeEcranReservations`
- [x] file `src/mesreservations.c` (every non-empty line, 165 lines)
  - [x] constant `HAUT_LISTE_RESERVATIONS`
  - [x] constant `PAS_LIGNE_RESERVATION`
  - [x] constant `ESPACE_CARTES`
  - [x] global `zoneListeReservations`
  - [x] function `initialiserEcranReservations`
  - [x] function `hauteurCarteReservation`
  - [x] function `estAMoi`
  - [x] function `hauteurTotale`
  - [x] function `zoneCarteReservation`
  - [x] function `zoneAnnulerReservation`
  - [x] function `gererEcranReservations`
  - [x] function `dessinerStatut`
  - [x] function `dessinerCarteReservation`
  - [x] function `dessinerEcranReservations`

## demo.html
- [x] file `src/demo.c` (every non-empty line, 138 lines)
  - [x] constant `NB_VENDEURS`
  - [x] constant `NB_ACHETEURS`
  - [x] constant `NB_EXEMPLES`
  - [x] constant `MOT_DE_PASSE_DEMO`
  - [x] struct `TypeVendeurDemo`
  - [x] struct `TypeExemple`
  - [x] global `vendeurs`
  - [x] global `acheteurs`
  - [x] global `exemples`
  - [x] function `creerUtilisateurs`
  - [x] function `creerProduits`
  - [x] function `main`

## memoire.html
- [x] file `src/memoire.h` (every non-empty line, 13 lines)
  - [x] constant `malloc`
  - [x] constant `free`
- [x] file `src/memoire.c` (every non-empty line, 29 lines)
  - [x] global `nbAllocations`
  - [x] global `nbLiberations`
  - [x] function `afficherBilanMemoire`
  - [x] function `allouerCompte`
  - [x] function `libererCompte`

## Other pages
- [x] `index.html`: Course map
- [x] `notions.html`: Notions outside your lessons
- [x] `a1-create-account.html`: Create an account
- [x] `a2-login.html`: Log in
- [x] `a3-add-product.html`: Add a product
- [x] `a4-reserve.html`: Reserve
- [x] `a5-pickup.html`: Confirm a pickup
- [x] `a6-cancel.html`: Cancel a reservation
- [x] `a7-expiry.html`: A reservation expires
- [x] `a8-reopen.html`: Close and reopen the app
- [x] `disk.html`: Files on disk
- [x] `makefile.html`: Makefile and compiling
