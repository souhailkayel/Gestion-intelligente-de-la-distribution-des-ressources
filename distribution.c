
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "distribution.h"
#include "ressource.h"
#include "beneficiaire.h"

bool verifier_distrubution_affecter(int idDist)
{
    FILE *f = fopen("distributions.txt", "r");

    if (f == NULL)
        return false;

    Distribution distribution;

    while (fscanf(f, " id:%d idDem:%d idRes:%d beneficiaire:%19s quantite:%d date:%14s",  &distribution.id, &distribution.idDemande, &distribution.idRessource, distribution.beneficiaire, &distribution.quantite, distribution.date) == 6)
    {
        if (distribution.id == idDist)
        {
            fclose(f);
            return true;
        }
    }

    fclose(f);
    return false;
}

void enregistrer_distribution(int idDemande, int idRes, char beneficiaire[20], int quantite, char dateDist[15])
{
    FILE *f = fopen("distributions.txt", "a");

    if (f == NULL)
    {
        printf("Impossible d'ouvrir distributions.txt.\n");
        return;
    }
    int idDist = idDemande;
    fprintf(f, "id:%d idDem:%d idRes:%d beneficiaire:%s quantite:%d date:%s\n", idDist, idDemande, idRes, beneficiaire, quantite, dateDist);
    fclose(f);
    printf("\nDistribution de la demande %d enregistree.\n", idDemande);
}

void distribuer_demande(FileFIFO *f)
{
    if (estVide(f))
    {
        printf("\nAucune demande en attente.\n");
        return;
    }
    Demande demandee = f->tete->val;
    Ressource r;
    int choix;
    char nomBenef[20];
    beneficiaire tab[max_beneficiaire];
    int nb = chargerBeneficiaires(tab);
    if (nb < 0 || nb > max_beneficiaire)
    {
        printf("Erreur de chargement des beneficiaires.\n");
        return;
    }

    int pos = recherche_beneficiaire(tab, nb, demandee.idBeneficiaire);
    if (pos != -1)
        strcpy(nomBenef, tab[pos].nom_b);
    else
        sprintf(nomBenef, "Benef_%d", demandee.idBeneficiaire);

    printf("\nDemande ID:%d affectee au beneficiaire:%s\n",  demandee.idDemande, nomBenef);
    printf("Ressource ID:%d Quantite:%d\n", demandee.idRessource, demandee.quantite);
    printf("\n1. Valider et distribuer");
    printf("\n2. Refuser");
    printf("\nVotre choix : ");
    if (scanf("%d", &choix) != 1)
        return;
    switch (choix)
    {
        case 1:

            if (verifierStockRessource(demandee.idRessource, demandee.quantite, &r))
            {
                char dateDist[15];
                printf("Entrer la date (JJ/MM/AAAA) : ");
                scanf("%14s", dateDist);
                deduireStock(demandee.idRessource, demandee.quantite);
                enregistrer_distribution( demandee.idDemande, demandee.idRessource, nomBenef, demandee.quantite, dateDist
                );
                defiler_dist(f, &demandee);
                printf("\nDistribution effectuee avec succes !\n");
                printf("Ressource : %s\n", r.nom);
                printf("Stock restant : %d %s\n", r.quantite - demandee.quantite, r.unite);
            }
            else
            {
                printf("\nStock insuffisant ou ressource introuvable.\n");
            }
            break;

        case 2:

            defiler_dist(f, &demandee);
            printf("\nLa demande %d est refusee.\n", demandee.idDemande);
            break;

        default:
            printf("\nChoix invalide.\n");
            break;
    }
}

void afficher_distributions(void)
{
    FILE *f = fopen("distributions.txt", "r");
    if (f == NULL)
    {
        printf("\nAucune distribution enregistree.\n");
        return;
    }

    Distribution dist;
    printf("\n%-5s %-10s %-10s %-20s %-10s %-12s\n", "ID", "ID_Demande", "ID_Res", "Beneficiaire", "Quantite", "Date");

    while (fscanf(f, " id:%d idDem:%d idRes:%d beneficiaire:%19s quantite:%d date:%14s", &dist.id, &dist.idDemande, &dist.idRessource, dist.beneficiaire, &dist.quantite, dist.date) == 6)
    {
        printf("%-5d %-10d %-10d %-20s %-10d %-12s\n", dist.id,  dist.idDemande, dist.idRessource, dist.beneficiaire, dist.quantite, dist.date);
    }

    fclose(f);
}

void Distribution_de_ressource_specifique(int idress)
{
    FILE *f = fopen("distributions.txt", "r");
    if (f == NULL)
    {
        printf("\nErreur d'ouverture du fichier distributions.txt.\n");
        return;
    }

    Distribution distribution;
    int total = 0;
    int nbdist = 0;
    while (fscanf(f, " id:%d idDem:%d idRes:%d beneficiaire:%19s quantite:%d date:%14s", &distribution.id, &distribution.idDemande, &distribution.idRessource, distribution.beneficiaire, &distribution.quantite, distribution.date) == 6)
    {
        if (distribution.idRessource == idress)
        {
            total += distribution.quantite;
            nbdist++;
        }
    }

    fclose(f);
    printf("\nLa ressource %d a fait l'objet de %d distributions.\n",idress, nbdist);
    printf("Quantite totale distribuee : %d\n", total);
}
