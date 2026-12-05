# Gestion intelligente de la distribution des ressources de mon stock.

Application console qui gère un dépôt de matériaux de construction : stock de ressources, fournisseurs, bénéficiaires, demandes, distributions, alertes de rupture et statistiques. Toutes les données sont persistées dans des **fichiers texte**.

---

## Fonctionnalités

| Module | Fonctionnalités |
|---|---|
| **1. Ressources** | Ajouter, afficher, supprimer, vérifier l'existence, ajouter une quantité au stock, modifier le prix |
| **2. Fournisseurs** | Ajouter, afficher, rechercher, modifier, supprimer |
| **3. Bénéficiaires** | Ajouter, afficher, rechercher, supprimer, modifier adresse, modifier téléphone |
| **4. Demandes** | Ajouter une demande, afficher la file, traiter la prochaine demande, compter les demandes en attente, consulter la tête de file, vérifier la disponibilité du stock |
| **5. Distributions** | Distribuer la demande en tête de file (valider ou refuser), afficher toutes les distributions, distributions d'une ressource donnée |
| **6. Alertes** | Détecter les ressources dont le stock est ≤ au seuil minimal (20 par défaut) et lister les fournisseurs correspondants, modifier le seuil |
| **7. Statistiques** | Valeur et nombre de types du stock, bilan global des distributions, moyenne distribuée par ressource, meilleurs bénéficiaires, ressource la plus distribuée en valeur |

---

## Structures de données utilisées

| Structure | Utilisation | Fichiers |
|---|---|---|
| **Arbre binaire de recherche** | Fournisseurs (clé : `id`), parcours infixe pour l'affichage | `fournisseur.c/.h` |
| **File (FIFO)** liste chaînée | Demandes en attente, traitées par ordre d'arrivée | `demande.c/.h` |
| **Pile** liste chaînée | Chargement des distributions pour les statistiques | `statistique.c/.h` |
| **Tableau statique** | Bénéficiaires (max. 200) | `beneficiaire.c/.h` |
| **Fichiers texte** | Persistance de toutes les données | `*.txt` |

---

## Organisation du projet

```
.
├── main.c               # Menu principal et sous-menus
├── ressource.c/.h       # Gestion du stock
├── fournisseur.c/.h     # Fournisseurs (arbre binaire de recherche)
├── beneficiaire.c/.h    # Bénéficiaires (tableau)
├── demande.c/.h         # Demandes (file FIFO)
├── distribution.c/.h    # Validation et historique des distributions
├── alerte.c/.h          # Alertes de stock et seuil minimal
├── statistique.c/.h     # Statistiques (pile de distributions)
│
├── ressourcee.txt       # Données : ressources
├── fournisseur.txt      # Données : fournisseurs
├── beneficiaires.txt    # Données : bénéficiaires
├── demandes.txt         # Données : demandes en attente
└── distributions.txt    # Données : distributions effectuées
```

---

## Compilation et exécution

Prérequis : un compilateur C (GCC recommandé).

```bash
gcc -Wall -o gestion_stock main.c ressource.c fournisseur.c beneficiaire.c demande.c distribution.c alerte.c statistique.c
./gestion_stock
```

Lancer l'exécutable **depuis le dossier contenant les fichiers `.txt`**, car ils sont ouverts par chemin relatif.

Avec Code::Blocks ou un autre IDE : ajouter tous les `.c` et `.h` au même projet.

---

## Utilisation

Au lancement, le programme charge les fournisseurs, les demandes et les bénéficiaires, puis affiche :

```
========================================
          GESTION DE MON STOCK
========================================
1. Gestion des Ressources
2. Gestion des Fournisseurs
3. Gestion des Beneficiaires
4. Gestion des Demandes
5. Gestion des Distributions
6. Alertes de Stock
7. Statistiques
0. Quitter
```

### Détail des choix du menu

#### 1. Gestion des Ressources

| Choix | Action | Résultat |
|---|---|---|
| 1. Ajouter une ressource | Saisie de l'ID (refusé s'il existe déjà), du nom, de la quantité, de l'unité et du prix (≥ 0) | La ressource est ajoutée à `ressourcee.txt` |
| 2. Afficher les ressources | Aucune saisie | Tableau : ID, Nom, Unité, Quantité, Prix |
| 3. Supprimer une ressource | Saisie de l'ID | La ressource est retirée du fichier, ou message « introuvable » |
| 4. Vérifier une ressource | Saisie de l'ID | Fiche de la ressource (ID, nom, unité, quantité, prix) ou « n'est pas trouvable » |
| 5. Ajouter une quantité au stock | Saisie de l'ID et de la quantité à ajouter | Le stock est mis à jour et le nouveau stock est affiché |
| 6. Modifier le prix | Saisie de l'ID et du nouveau prix (≥ 0) | Le prix est mis à jour dans le fichier et affiché |

#### 2. Gestion des Fournisseurs

Ce sous-menu se répète jusqu'à ce que l'on choisisse `0`.

| Choix | Action | Résultat |
|---|---|---|
| 1. Ajouter un fournisseur | Saisie de l'ID (unique), du nom, du téléphone et de l'ID de la ressource fournie | Insertion dans l'arbre + sauvegarde dans `fournisseur.txt` |
| 2. Afficher les fournisseurs | Aucune saisie | Tableau trié par ID croissant (parcours infixe) |
| 3. Rechercher un fournisseur | Saisie de l'ID | Fiche du fournisseur (ID, nom, téléphone, ID ressource) ou « aucun fournisseur trouvé » |
| 4. Modifier un fournisseur | Saisie de l'ID puis du nouveau nom, téléphone et ID ressource | Fournisseur modifié + sauvegarde |
| 5. Supprimer un fournisseur | Saisie de l'ID | Fournisseur supprimé de l'arbre + sauvegarde |
| 0. Retour | — | Retour au menu principal |

#### 3. Gestion des Bénéficiaires

| Choix | Action | Résultat |
|---|---|---|
| 1. Ajouter un bénéficiaire | Saisie de l'ID (> 0 et unique), du nom (lettres et espaces), de l'adresse et du téléphone (chiffres uniquement, 8 max) | Ajout au tableau et à `beneficiaires.txt` |
| 2. Afficher les bénéficiaires | Aucune saisie | Tableau : ID, Nom, Adresse, Téléphone |
| 3. Rechercher un bénéficiaire | Saisie de l'ID | Fiche du bénéficiaire ou « introuvable » |
| 4. Supprimer un bénéficiaire | Saisie de l'ID | Bénéficiaire supprimé et fichier sauvegardé |
| 5. Modifier le numéro de téléphone | Saisie de l'ID et du nouveau numéro | Numéro mis à jour et sauvegardé |
| 6. Modifier l'adresse | Saisie de l'ID et de la nouvelle adresse | Adresse mise à jour et sauvegardée |

#### 4. Gestion des Demandes

| Choix | Action | Résultat |
|---|---|---|
| 1. Ajouter une demande | Saisie de l'ID demande, de l'ID bénéficiaire, de l'ID ressource et de la quantité | La demande est placée en fin de file et sauvegardée dans `demandes.txt` |
| 2. Afficher les demandes | Aucune saisie | Liste de toutes les demandes en attente, dans l'ordre d'arrivée |
| 3. Traiter la prochaine demande | Aucune saisie | Si le stock est suffisant : le stock est déduit et la demande est retirée de la file. Sinon : message « stock insuffisant ». Ce choix ne crée pas d'enregistrement de distribution (voir menu 5) |
| 4. Nombre de demandes en attente | Aucune saisie | Nombre de demandes dans la file |
| 5. Consulter la prochaine demande | Aucune saisie | Affiche la demande en tête de file sans la retirer |
| 6. Vérifier la disponibilité du stock | Saisie de l'ID ressource et de la quantité voulue | « Stock suffisant » avec la quantité disponible, ou « insuffisant / introuvable » |

#### 5. Gestion des Distributions

| Choix | Action | Résultat |
|---|---|---|
| 1. Distribuer une demande | Affiche la demande en tête de file avec le nom du bénéficiaire, puis demande `1` (valider) ou `2` (refuser) | **Valider** : saisie de la date, vérification et déduction du stock, enregistrement dans `distributions.txt`, retrait de la demande, affichage du stock restant. **Refuser** : la demande est simplement retirée de la file |
| 2. Afficher toutes les distributions | Aucune saisie | Tableau : ID, ID demande, ID ressource, bénéficiaire, quantité, date |
| 3. Distributions d'une ressource | Saisie de l'ID de la ressource | Nombre de distributions et quantité totale distribuée pour cette ressource |

#### 6. Alertes de Stock

| Choix | Action | Résultat |
|---|---|---|
| 1. Vérifier les alertes de stock | Aucune saisie | Pour chaque ressource dont la quantité est ≤ au seuil : nom, quantité disponible, seuil, message « Veuillez charger le stock », puis liste des fournisseurs de cette ressource (ou « aucun fournisseur disponible ») |
| 2. Modifier le seuil minimal | Saisie du nouveau seuil (≥ 0, valeur par défaut : 20) | Le seuil est mis à jour |

#### 7. Statistiques

| Choix | Action | Résultat |
|---|---|---|
| 1. Statistiques du stock | Aucune saisie | Nombre de types de ressources et valeur totale du stock (DT) |
| 2. Statistiques globales des distributions | Aucune saisie | Nombre de distributions, total d'unités livrées, valeur totale livrée (DT) |
| 3. Moyenne distribuée d'une ressource | Saisie de l'ID de la ressource | Nombre de distributions, quantité totale, quantité moyenne par distribution et prix total |
| 4. Meilleurs bénéficiaires | Aucune saisie | Bénéficiaire le plus servi en quantité et celui le plus servi en nombre de demandes |
| 5. Statistiques ressources / prix | Aucune saisie | Ressource dont le montant total distribué est le plus élevé (nom, ID, montant, unités) |

---

## Format des fichiers de données

**`ressourcee.txt`**
```
id:1 nom:Ciment_CPJ45 unite:sac quantite:150 prix:30.000
```

**`fournisseur.txt`**
```
id:10 nom:Ciments_Carthage telephone:71234567 idressource:1
```

**`beneficiaires.txt`**
```
ID benificiare: 1; Nom benificiare: Ste_Bati_Sud;Adresse :Zone_Ind_Manouba;Num_tel :22458910
```

**`demandes.txt`**
```
ID demande :105;ID benificiare :5;ID ressource :7;Quantite :10
```

**`distributions.txt`**
```
id:1 idDem:1 idRes:1 beneficiaire:Ste_Bati_Sud quantite:30 date:28/11/2026
```

Les noms ne doivent pas contenir d'espaces dans les fichiers de ressources, fournisseurs et distributions (utiliser `_`).

---

## Auteur

Kayel Souhail  
Tbolbi Raslen
