#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include "ressource.h"
#include "fournisseur.h"
#include "beneficiaire.h"
#include "demande.h"
#include "distribution.h"
#include "alerte.h"
#include "statistique.h"

int main()
{
    int choix, sousChoix, id;
    Node *rootFournisseur = chargerFournisseurs();
    file f = chargerDemandes();
    beneficiaire tabB[max_beneficiaire];
    int nbBeneficiaires = chargerBeneficiaires(tabB);

    do {
        printf("\n============================================\n");
        printf("         GESTION DE MON STOCK - MENU        \n");
        printf("============================================\n");
        printf("  1. Gestion des Ressources\n");
        printf("  2. Gestion des Fournisseurs\n");
        printf("  3. Gestion des Beneficiaires\n");
        printf("  4. Gestion des Demandes\n");
        printf("  5. Gestion des Distributions\n");
        printf("  6. Alertes de Stock\n");
        printf("  7. Statistiques\n");
        printf("--------------------------------------------\n");
        printf("  0. Quitter\n");
        printf("============================================\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            /* 1. MODULE RESSOURCES */
            case 1:
                printf("\n--------- GESTION DES RESSOURCES -----------\n");
                printf("  1. Ajouter une ressource\n");
                printf("  2. Afficher les ressources\n");
                printf("  3. Supprimer une ressource\n");
                printf("  4. Verifier une ressource\n");
                printf("  5. Ajouter une quantite au stock\n");
                printf("  6. Modifier le prix d'une ressource\n");
                printf("--------------------------------------------\n");
                printf("Sous-choix : ");
                scanf("%d", &sousChoix);

                switch (sousChoix) {
                    case 1: ajouterRessource(); break;
                    case 2: afficherRessources(); break;
                    case 3:
                        printf("ID ressource a supprimer : ");
                        scanf("%d", &id);
                        supprimerRessource(id);
                        break;
                    case 4:
                        printf("ID ressource a verifier : ");
                        scanf("%d", &id);
                        verifierRessource(id);
                        break;
                    case 5: ajouter_quantite_Ressource(); break;
                    case 6: modifierPrixRessource(); break;
                    default: printf("Sous-choix invalide.\n");
                }
                break;

            /* 2. MODULE FOURNISSEURS */
            case 2:
                do {
                    printf("\n-------- GESTION DES FOURNISSEURS ----------\n");
                    printf("  1. Ajouter un fournisseur\n");
                    printf("  2. Afficher les fournisseurs\n");
                    printf("  3. Rechercher un fournisseur\n");
                    printf("  4. Modifier un fournisseur\n");
                    printf("  5. Supprimer un fournisseur\n");
                    printf("  0. Retour au menu principal\n");
                    printf("--------------------------------------------\n");
                    printf("Sous-choix : ");
                    scanf("%d", &sousChoix);

                    switch (sousChoix) {
                        case 1:
                            ajouterFournisseur(&rootFournisseur);
                            sauvegarderFournisseurs(rootFournisseur);
                            break;

                        case 2:
                            afficherFournisseurs(rootFournisseur);
                            break;

                        case 3:
                            printf("ID fournisseur : ");
                            scanf("%d", &id);
                            rechercherFournisseur(rootFournisseur, id);
                            break;

                        case 4:
                            printf("ID fournisseur a modifier : ");
                            scanf("%d", &id);
                            if (fournisseurexiste(rootFournisseur, id)) {
                                modifierFournisseur(rootFournisseur, id);
                                sauvegarderFournisseurs(rootFournisseur);
                            } else {
                                printf("\nAucun fournisseur trouve avec l'ID %d.\n", id);
                            }
                            break;

                        case 5:
                            printf("ID fournisseur a supprimer : ");
                            scanf("%d", &id);
                            if (fournisseurexiste(rootFournisseur, id)) {
                                supprimerFournisseur(&rootFournisseur, id);
                                sauvegarderFournisseurs(rootFournisseur);
                                printf("Fournisseur ID %d supprime avec succes.\n", id);
                            } else {
                                printf("\nAucun fournisseur trouve avec l'ID %d.\n", id);
                            }
                            break;

                        case 0:
                            break;

                        default:
                            printf("Sous-choix invalide.\n");
                    }
                } while (sousChoix != 0);
                break;

            /* 3. MODULE BENEFICIAIRES */
            case 3:
                printf("\n-------- GESTION DES BENEFICIAIRES ---------\n");
                printf("  1. Ajouter un beneficiaire\n");
                printf("  2. Afficher les beneficiaires\n");
                printf("  3. Rechercher un beneficiaire\n");
                printf("  4. Supprimer un beneficiaire\n");
                printf("  5. Modifier le numero de telephone\n");
                printf("  6. Modifier l'adresse\n");
                printf("--------------------------------------------\n");
                printf("Sous-choix : ");
                scanf("%d", &sousChoix);

                switch (sousChoix) {
                    case 1:
                        nbBeneficiaires = ajout_benificiaire(tabB, nbBeneficiaires);
                        sauvegarderbeneficiaires(tabB, nbBeneficiaires);
                        break;
                    case 2:
                        afficherbenificiaire(tabB, nbBeneficiaires);
                        break;

                    case 3: {
                        printf("ID beneficiaire a rechercher : ");
                        scanf("%d", &id);
                        int pos = recherche_beneficiaire(tabB, nbBeneficiaires, id);
                        if (pos != -1) {
                            printf("Trouve : ID=%d | Nom=%s | Adresse=%s | Tel=%s\n",
                                   tabB[pos].id_b, tabB[pos].nom_b, tabB[pos].adresse_b, tabB[pos].num_tel_b);
                        } else {
                            printf("Beneficiaire introuvable.\n");
                        }
                        break;
                    }
                    case 4:
                        nbBeneficiaires = supprimerbeneficiaire(tabB, nbBeneficiaires);
                        sauvegarderbeneficiaires(tabB, nbBeneficiaires);
                        break;
                    case 5:
                        modifiernumeroBeneficiaire(tabB, nbBeneficiaires);
                        sauvegarderbeneficiaires(tabB, nbBeneficiaires);
                        break;
                    case 6:
                        modifierAdresse(tabB, nbBeneficiaires);
                        sauvegarderbeneficiaires(tabB, nbBeneficiaires);
                        break;
                    default:
                        printf("Sous-choix invalide.\n");
                }
                break;

            /* 4. MODULE DEMANDES */
            case 4:
                printf("\n---------- GESTION DES DEMANDES ------------\n");
                printf("  1. Ajouter une demande\n");
                printf("  2. Afficher les demandes\n");
                printf("  3. Traiter la prochaine demande\n");
                printf("  4. Nombre de demandes en attente\n");
                printf("  5. Consulter la prochaine demande\n");
                printf("  6. Verifier la disponibilite du stock pour une ressource\n");
                printf("--------------------------------------------\n");
                printf("Sous-choix : ");
                scanf("%d", &sousChoix);

                switch (sousChoix) {
                    case 1: {
                        Demande d;
                        printf("ID Demande : ");
                        scanf("%d", &d.idDemande);
                        printf("ID Beneficiaire : ");
                        scanf("%d", &d.idBeneficiaire);
                        printf("ID Ressource : ");
                        scanf("%d", &d.idRessource);
                        printf("Quantite : ");
                        scanf("%d", &d.quantite);

                        enfiler(&f, d);
                        sauvegarderDemandes(f);
                        printf("Demande ajoutee avec succes !\n");
                        break;
                    }
                    case 2:
                        afficher_demandes(f);
                        break;
                    case 3: {
                        if (est_vide(f)) {
                            printf("Aucune demande en attente a traiter.\n");
                        } else {
                            Demande d = premier_elt(f);
                            Ressource r;
                            if (verifierStockRessource(d.idRessource, d.quantite, &r)) {
                                printf("Traitement de la demande %d (%d %s de %s)...\n",
                                       d.idDemande, d.quantite, r.unite, r.nom);
                                deduireStock(d.idRessource, d.quantite);
                                defiler(&f);
                                sauvegarderDemandes(f);
                                printf("Demande traitee et stock mis a jour !\n");
                            } else {
                                printf("Stock insuffisant pour traiter la demande %d !\n", d.idDemande);
                            }
                        }
                        break;
                    }
                    case 4:
                        printf("Nombre total de demandes en attente : %d\n", nombre_demande(f));
                        break;
                    case 5: {
                        if (est_vide(f)) {
                            printf("La file des demandes est vide.\n");
                        } else {
                            Demande d = premier_elt(f);
                            printf("Prochaine demande -> ID: %d | Beneficiaire: %d | Ressource: %d | Quantite: %d\n", d.idDemande, d.idBeneficiaire, d.idRessource, d.quantite);
                        }
                        break;
                    }
                    case 6: {
                        int idRess, qte;
                        Ressource r;
                        printf("ID de la ressource : ");
                        scanf("%d", &idRess);
                        printf("Quantite demandee : ");
                        scanf("%d", &qte);

                        if (verifierStockRessource(idRess, qte, &r)) {
                            printf("Stock suffisant ! Ressource : %s (Disponible : %d %s)\n",
                                   r.nom, r.quantite, r.unite);
                        } else {
                            printf("Stock insuffisant ou ressource introuvable.\n");
                        }
                        break;
                    }
                    default:
                        printf("Sous-choix invalide.\n");
                }
                break;

            /* 5. MODULE DISTRIBUTIONS */
            case 5: {
                int choixDist;
                int idress;

                printf("\n-------- GESTION DES DISTRIBUTIONS ---------\n");
                printf("  1. Distribuer une demande\n");
                printf("  2. Afficher toutes les distributions\n");
                printf("  3. Afficher les distributions d'une ressource specifique\n");
                printf("--------------------------------------------\n");
                printf("Votre choix : ");
                scanf("%d", &choixDist);

                switch (choixDist) {
                    case 1:
                        distribuer_demande(&f);
                        break;

                    case 2:
                        afficher_distributions();
                        break;

                    case 3:
                        printf("Donner l'ID de la ressource : ");
                        scanf("%d", &idress);
                        Distribution_de_ressource_specifique(idress);
                        break;

                    default:
                        printf("Choix invalide !\n");
                        break;
                }
                break;
            }

            /* 6. MODULE ALERTES */
            case 6: {
                int nouveauSeuil;
                printf("\n------------ ALERTES DE STOCK --------------\n");
                printf("  1. Verifier les alertes de stock\n");
                printf("  2. Modifier le seuil minimal\n");
                printf("--------------------------------------------\n");
                printf("Sous-choix : ");
                scanf("%d", &sousChoix);

                switch (sousChoix) {
                    case 1:
                        verifieralertestock(rootFournisseur);
                        break;
                    case 2:
                        printf("Entrez le nouveau seuil minimal : ");
                        scanf("%d", &nouveauSeuil);
                        modifierSeuilMinimal(nouveauSeuil);
                        break;
                    default:
                        printf("Sous-choix invalide.\n");
                }
                break;
            }

            /* 7. MODULE STATISTIQUES */
            case 7: {
                NoeudPile *sommet = chargerPileDistributions();
                printf("\n-------------- STATISTIQUES ----------------\n");
                printf("  1. Statistiques du stock\n");
                printf("  2. Statistiques globales des distributions\n");
                printf("  3. Moyenne distribuee d'une ressource\n");
                printf("  4. Meilleurs beneficiaires\n");
                printf("  5. Statistiques ressources / prix\n");
                printf("--------------------------------------------\n");
                printf("Sous-choix : ");
                scanf("%d", &sousChoix);

                switch (sousChoix) {
                    case 1:
                        statsStock();
                        break;
                    case 2:
                        statsDistributionsGlobales(sommet);
                        break;
                    case 3:
                        printf("ID de la ressource : ");
                        scanf("%d", &id);
                        moyenneDistribueeUneressouurce(sommet, id);
                        break;
                    case 4:
                        meilleursBeneficiaires(sommet);
                        break;
                    case 5:
                        stat_ressouece_prix(sommet);
                        break;
                    default:
                        printf("Sous-choix invalide.\n");
                }

                while (sommet != NULL) {
                    NoeudPile *tmp = sommet;
                    sommet = sommet->suivant;
                    free(tmp);
                }
                break;
            }

            case 0:
                printf("\n============================================\n");
                printf("          Fermeture du programme...         \n");
                printf("============================================\n");
                break;

            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);

    return 0;
}
