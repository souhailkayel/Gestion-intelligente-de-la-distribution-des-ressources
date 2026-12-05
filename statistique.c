#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "statistique.h"

NoeudPile* chargerPileDistributions()
{
    NoeudPile *sommet = NULL;
    FILE *f = fopen("distributions.txt", "r");
    if (f == NULL) return NULL;
    Distribution d;
    while (fscanf(f, " id:%d idDem:%d idRes:%d beneficiaire:%19s quantite:%d date:%14s",
                  &d.id, &d.idDemande, &d.idRessource, d.beneficiaire, &d.quantite, d.date) == 6) {
        NoeudPile *nouv = (NoeudPile*)malloc(sizeof(NoeudPile));
        if (nouv != NULL) {
            nouv->data = d;
            nouv->suivant = sommet;
            sommet = nouv;
        }
    }
    fclose(f);
    return sommet;
}

void statsStock()
{
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("Stock : fichier ressourcee.txt introuvable.\n");
        return;
    }

    Ressource r;
    int nbTypes = 0;
    float valeurTotaleStock = 0.0;
    while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
        nbTypes++;
        valeurTotaleStock += (r.quantite * r.prix);
    }
    fclose(f);
    printf("Types de ressources   : %d\n", nbTypes);
    printf("Valeur totale stock   : %.3f DT\n", valeurTotaleStock);
}

void statsDistributionsGlobales(NoeudPile *sommet)
{
    if (sommet == NULL) {
        printf("\nAucune distribution faite\n");
        return;
    }
    int nbdis = 0;
    int totalDistribue = 0;
    float valeurTotaleDistribuee = 0.0;
    NoeudPile *dis = sommet;
    while (dis != NULL) {
        nbdis++;
        totalDistribue += dis->data.quantite;
        float prixress = 0.0;
        FILE *f = fopen("ressourcee.txt", "r");
        if (f != NULL) {
            Ressource r;
            while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
                if (r.id == dis->data.idRessource) {
                    prixress = r.prix;
                    break;
                }
            }
            fclose(f);
        }
        valeurTotaleDistribuee += (dis->data.quantite * prixress);
        dis = dis->suivant;
    }
    printf("\nDistributions faites  : %d\n", nbdis);
    printf("Total unites livrees  : %d\n", totalDistribue);
    printf("Valeur totale livree  : %.3f DT\n", valeurTotaleDistribuee);
}

void moyenneDistribueeUneressouurce(NoeudPile *sommet, int idresssourcee)
{
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }
    Ressource r;
    char nomress[20];
    float prixress = 0.0;
    bool test = false;
    while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
        if (r.id == idresssourcee) {
            strcpy(nomress, r.nom);
            prixress = r.prix;
            test = true;
            break;
        }
    }
    fclose(f);
    if (test == false) {
        printf("\nLa ressource ID %d n'existe pas dans le stock.\n", idresssourcee);
        return;
    }
    if (sommet == NULL) {
        printf("\nAucune distribution enregistree.\n");
        return;
    }

    int quanttotale = 0, nbdis = 0;
    NoeudPile *courant = sommet;
    while (courant != NULL) {
        if (courant->data.idRessource == idresssourcee) {
            quanttotale += courant->data.quantite;
            nbdis++;
        }
        courant = courant->suivant;
    }
    if (nbdis == 0) {
        printf("\nAucune distribution trouvee pour '%s' (ID %d).\n", nomress, idresssourcee);
    } else {
        float moyenne = (float)quanttotale / nbdis;
        printf("\nRessource '%s' (ID %d) :\n", nomress, idresssourcee);
        printf("  Nombre de distributions : %d\n", nbdis);
        printf("  Quantite totale distribuer  : %d\n", quanttotale);
        printf("  Quantite moyenne par distribution : %.3f \n", moyenne);
        printf("  Prix totale   : %.3f DT\n", quanttotale * prixress);
    }
}

void meilleursBeneficiaires(NoeudPile *sommet)
{
    if (sommet == NULL) {
        printf("\nAucune distribution enregistree.\n");
        return;
    }
    char noms[100][20];
    int quanttot[100];
    int nbdemandee[100];
    int nbbenifciare = 0;
    NoeudPile *courant = sommet;
    while (courant != NULL) {
        char *benef = courant->data.beneficiaire;
        int qte = courant->data.quantite;
        int i = 0;
        bool test = false;
        while (i < nbbenifciare) {
            int k = 0;
            while (noms[i][k] != '\0' && benef[k] != '\0' && noms[i][k] == benef[k]) {
                k++;
            }
            if (noms[i][k] == '\0' && benef[k] == '\0') {
                quanttot[i] += qte;
                nbdemandee[i]++;
                test = true;
                break;
            }
            i++;
        }
        if (test == false && nbbenifciare < 100) {
            int c = 0;
            while (benef[c] != '\0' && c < 19) {
                noms[nbbenifciare][c] = benef[c];
                c++;
            }
            noms[nbbenifciare][c] = '\0';
            quanttot[nbbenifciare] = qte;
            nbdemandee[nbbenifciare] = 1;
            nbbenifciare++;
        }
        courant = courant->suivant;
    }
    if (nbbenifciare == 0) {
        printf("\nAucun beneficiaire enregistre.\n");
        return;
    }
    int idmaxqt = 0, idmaxdemande = 0, j = 1;
    while (j < nbbenifciare) {
        if (quanttot[j] > quanttot[idmaxqt]) idmaxqt = j;
        if (nbdemandee[j] > nbdemandee[idmaxdemande]) idmaxdemande = j;
        j++;
    }
    printf("  [1] Plus servi en QUANTITE   : %s (%d unites recues)\n", noms[idmaxqt], quanttot[idmaxqt]);
    printf("  [2] Plus servi en DEMANDES   : %s (%d demandes validees)\n", noms[idmaxdemande], nbdemandee[idmaxdemande]);
}

void stat_ressouece_prix(NoeudPile *sommet)
{
    if (sommet == NULL) {
        printf("\nAucune distribution enregistree.\n");
        return;
    }
    int ids[100];
    int quanttot[100];
    int nbress = 0;
    NoeudPile *courant = sommet;
    while (courant != NULL) {
        int idress = courant->data.idRessource;
        int qte = courant->data.quantite;
        int i = 0;
        bool test = false;
        while (i < nbress) {
            if (ids[i] == idress) {
                quanttot[i] += qte;
                test = true;
                break;
            }
            i++;
        }
        if (test == false && nbress < 100) {
            ids[nbress] = idress;
            quanttot[nbress] = qte;
            nbress++;
        }
        courant = courant->suivant;
    }
    if (nbress == 0) {
        printf("\nAucune distribution enregistree.\n");
        return;
    }
    char noms[100][20];
    float montant[100];
    int j = 0;
    while (j < nbress) {
        noms[j][0] = '\0';
        float prixunitaire = 0.0;
        FILE *f = fopen("ressourcee.txt", "r");
        if (f != NULL) {
            Ressource r;
            while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
                if (r.id == ids[j]) {
                    int m = 0;
                    while (r.nom[m] != '\0' && m < 19) {
                        noms[j][m] = r.nom[m];
                        m++;
                    }
                    noms[j][m] = '\0';
                    prixunitaire = r.prix;
                    break;
                }
            }
            fclose(f);
        }
        montant[j] = quanttot[j] * prixunitaire;
        j++;
    }
    int idrm = 0;
    int k = 1;
    while (k < nbress) {
        if (montant[k] > montant[idrm]) {
            idrm = k;
        }
        k++;
    }
    printf("\n La ressource la plus vendue en prix total : %s (ID %d) %.3f DT (%d unites)\n", noms[idrm], ids[idrm], montant[idrm], quanttot[idrm]);
}