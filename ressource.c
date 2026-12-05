#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "ressource.h"

bool ressource_existe(int idress)
{
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        return false;
    }
    Ressource r;
    while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
        if (r.id == idress) {
            fclose(f);
            return true;
        }
    }
    fclose(f);
    return false;
}

void ajouterRessource()
{
    Ressource r;
    FILE *f;
    printf("id : ");
    scanf("%d", &r.id);
    while (ressource_existe(r.id)) {
        printf("verifier votre id car l'id:%d est deja existe : ", r.id);
        scanf("%d", &r.id);
    }
    printf("nom : ");
    scanf("%19s", r.nom);
    printf("quantite : ");
    scanf("%d", &r.quantite);
    printf("unite : ");
    scanf("%9s", r.unite);
    printf("prix unitaire : ");
    scanf("%f", &r.prix);
    while (r.prix < 0) {
        printf("le prix doit etre positif. prix unitaire : ");
        scanf("%f", &r.prix);
    }

    if ((f = fopen("ressourcee.txt", "a")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier de ressources.\n");
        return;
    }
    fprintf(f, "id:%d nom:%s unite:%s quantite:%d prix:%.3f\n", r.id, r.nom, r.unite, r.quantite, r.prix);
    fclose(f);
    printf("\nRessource ajoutee avec succes.\n");
}

void afficherRessources()
{
    Ressource r;
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier de ressourcee.\n");
        return;
    }
    printf("\n%-5s %-20s %-10s %-10s %-12s\n", "ID", "Nom", "Unite", "Quantite", "Prix");
    while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
        printf("%-5d %-20s %-10s %-10d %-12.2f\n", r.id, r.nom, r.unite, r.quantite, r.prix);
    }
    fclose(f);
}

void supprimerRessource(int idressource)
{
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return;
    }
    Ressource t[200];
    int n = 0;
    bool test = false;
    while (n < 200 && fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &t[n].id, t[n].nom, t[n].unite, &t[n].quantite, &t[n].prix) == 5) {
        n++;
    }
    fclose(f);
    if ((f = fopen("ressourcee.txt", "w")) == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        if (t[i].id == idressource) {
            test = true;
        } else {
            fprintf(f, "id:%d nom:%s unite:%s quantite:%d prix:%.3f\n", t[i].id, t[i].nom, t[i].unite, t[i].quantite, t[i].prix);
        }
    }
    fclose(f);
    if (test == true) {
        printf("La ressource %d est supprimee.\n", idressource);
    } else {
        printf("La ressource %d introuvable.\n", idressource);
    }
}

void verifierRessource(int idressource)
{
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier.\n");
        return;
    }
    Ressource r;
    bool test = false;
    while (test == false && fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
        if (r.id == idressource) {
            test = true;
            printf("\nLa ressource existe :\n");
            printf("Id       : %d\n", r.id);
            printf("Nom      : %s\n", r.nom);
            printf("Unite    : %s\n", r.unite);
            printf("Quantite : %d\n", r.quantite);
            printf("Prix     : %.3f\n", r.prix);
        }
    }
    fclose(f);
    if (test == false) {
        printf("\nLa ressource n'est pas trouvable.\n");
    }
}

void ajouter_quantite_Ressource()
{
    int idress, qteajoutee;
    printf("ID de la ressource a ajouter : ");
    scanf("%d", &idress);
    printf("quantite a ajouter au stock : ");
    scanf("%d", &qteajoutee);

    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }
    Ressource t[200];
    int n = 0;
    bool test = false;
    while (n < 200 && fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &t[n].id, t[n].nom, t[n].unite, &t[n].quantite, &t[n].prix) == 5) {
        if (t[n].id == idress) {
            t[n].quantite = t[n].quantite + qteajoutee;
            test = true;
            printf("\nl'ajout se fait avec succes et le nouveau stock sera '%d %s' : %d %s\n", idress, t[n].nom, t[n].quantite, t[n].unite);
        }
        n++;
    }
    fclose(f);
    if (test == false) {
        printf("\nla ressource de l'id %d introuvable.\n", idress);
        return;
    }
    if ((f = fopen("ressourcee.txt", "w")) == NULL) {
        printf("\nimpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "id:%d nom:%s unite:%s quantite:%d prix:%.3f\n",
                t[i].id, t[i].nom, t[i].unite, t[i].quantite, t[i].prix);
    }
    fclose(f);
}

void modifierPrixRessource()
{
    int idress;
    float nouveauprix;
    printf("ID de la ressource qui tu peut changer ca prix: ");
    scanf("%d", &idress);
    printf("Entre le nouveau prix unitaire : ");
    scanf("%f", &nouveauprix);
    while (nouveauprix < 0) {
        printf("Le prix doit etre > 0.\n");
        printf("Entrer le nouveau prix unitaire : ");
        scanf("%f", &nouveauprix);
    }
    FILE *f;
    if ((f = fopen("ressourcee.txt", "r")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }
    Ressource t[200];
    int n = 0;
    bool test = false;
    while (n < 200 && fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &t[n].id, t[n].nom, t[n].unite, &t[n].quantite, &t[n].prix) == 5) {
        if (t[n].id == idress) {
            t[n].prix = nouveauprix;
            test = true;
            printf("\nLe prix unitaire de'%s' (ID %d) sera:  %.2f\n", t[n].nom, idress, t[n].prix);
        }
        n++;
    }
    fclose(f);
    if (test == false) {
        printf("\nLa ressource de l'id %d est introuvable.\n", idress);
        return;
    }
    if ((f = fopen("ressourcee.txt", "w")) == NULL) {
        printf("\nImpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }
    int i = 0;
    while (i < n) {
        fprintf(f, "id:%d nom:%s unite:%s quantite:%d prix:%.3f\n", t[i].id, t[i].nom, t[i].unite, t[i].quantite, t[i].prix);
        i++;
    }
    fclose(f);
}
