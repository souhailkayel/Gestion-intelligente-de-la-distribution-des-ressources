#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "demande.h"
#include "ressource.h"

file file_vide() {
    file f;
    f.tete = NULL;
    f.queue = NULL;
    return f;
}

bool est_vide(file f) {
    return f.tete == NULL;
}

void enfiler(file *f, Demande info) {
    NodeDemande *nouveau = malloc(sizeof(NodeDemande));
    if (nouveau == NULL) {
        printf("Erreur d'allocation memoire !\n");
        return;
    }
    nouveau->val = info;
    nouveau->suiv = NULL;

    if (est_vide(*f)) {
        f->tete = nouveau;
        f->queue = nouveau;
    } else {
        f->queue->suiv = nouveau;
        f->queue = nouveau;
    }
}

Demande premier_elt(file f) {
    Demande d = {0, 0, 0, 0};
    if (est_vide(f)) {
        printf("La file est vide !\n");
        return d;
    }
    return f.tete->val;
}

void defiler(file *f) {
    NodeDemande *temp;
    if (est_vide(*f)) {
        printf("La file est vide !\n");
        return;
    }
    temp = f->tete;
    if (f->tete == f->queue) {
        f->tete = NULL;
        f->queue = NULL;
    } else {
        f->tete = f->tete->suiv;
    }
    free(temp);
}

void afficher_demandes(file f) {
    if (est_vide(f)) {
        printf("Aucune demande a traiter.\n");
        return;
    }
    NodeDemande *temp = f.tete;
    while (temp != NULL) {
        printf("\nID demande      : %d", temp->val.idDemande);
        printf("\nID beneficiaire : %d", temp->val.idBeneficiaire);
        printf("\nID ressource    : %d", temp->val.idRessource);
        printf("\nQuantite        : %d\n", temp->val.quantite);
        temp = temp->suiv;
    }
}

int nombre_demande(file f) {
    int n = 0;
    NodeDemande *temp = f.tete;
    while (temp != NULL) {
        n++;
        temp = temp->suiv;
    }
    return n;
}

file chargerDemandes(void) {
    file f = file_vide();
    Demande d;
    FILE *fp = fopen("demandes.txt", "r");
    if (fp == NULL) {
        return f;
    }

    while (fscanf(fp, " ID demande :%d;ID benificiare :%d;ID ressource :%d;Quantite :%d",
                  &d.idDemande,
                  &d.idBeneficiaire,
                  &d.idRessource,
                  &d.quantite) == 4) {
        enfiler(&f, d);
    }

    fclose(fp);
    return f;
}

void sauvegarderDemandes(file f) {
    FILE *fp = fopen("demandes.txt", "w");
    if (fp == NULL) {
        printf("Erreur d'ouverture du fichier !\n");
        return;
    }

    NodeDemande *temp = f.tete;
    while (temp != NULL) {
        fprintf(fp, "ID demande :%d;ID benificiare :%d;ID ressource :%d;Quantite :%d\n",
                temp->val.idDemande,
                temp->val.idBeneficiaire,
                temp->val.idRessource,
                temp->val.quantite);
        temp = temp->suiv;
    }

    fclose(fp);
}
void ajouterDemande(file *f) {
    Demande d;
    printf("ID demande : ");
    scanf("%d", &d.idDemande);
    printf("ID beneficiaire : ");
    scanf("%d", &d.idBeneficiaire);
    printf("ID ressource : ");
    scanf("%d", &d.idRessource);
    printf("Quantite : ");
    scanf("%d", &d.quantite);

    enfiler(f, d);
    sauvegarderDemandes(*f);
    printf("Demande ajoutee avec succes !\n");
}

bool estVide(FileFIFO *f) {
    return (f == NULL || f->tete == NULL);
}

void defiler_dist(FileFIFO *f, Demande *d) {
    if (estVide(f)) {
        return;
    }
    NodeDemande *temp = f->tete;
    if (d != NULL) {
        *d = temp->val;
    }
    if (f->tete == f->queue) {
        f->tete = NULL;
        f->queue = NULL;
    } else {
        f->tete = f->tete->suiv;
    }
    free(temp);
    sauvegarderDemandes(*f);
}

bool verifierStockRessource(int idRessource, int quantiteDemandee, Ressource *r) {
    r->id = idRessource;
    strcpy(r->nom, "Inconnue");
    strcpy(r->unite, "");
    r->quantite = 0;
    r->prix = 0.0f;

    FILE *f = fopen("ressourcee.txt", "r");
    if (f == NULL) {
        return false;
    }

    Ressource temp;
    while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f",
                  &temp.id, temp.nom, temp.unite, &temp.quantite, &temp.prix) == 5) {
        if (temp.id == idRessource) {
            *r = temp;
            fclose(f);
            return (temp.quantite >= quantiteDemandee);
        }
    }

    fclose(f);
    return false;
}

void deduireStock(int idRessource, int quantite) {
    FILE *f = fopen("ressourcee.txt", "r");
    if (f == NULL) {
        printf("\nImpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }

    Ressource t[200];
    int n = 0;
    while (n < 200 && fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f",  &t[n].id, t[n].nom, t[n].unite, &t[n].quantite, &t[n].prix) == 5) {
        if (t[n].id == idRessource) {
            t[n].quantite -= quantite;
            if (t[n].quantite < 0) {
                t[n].quantite = 0;
            }
        }
        n++;
    }
    fclose(f);

    f = fopen("ressourcee.txt", "w");
    if (f == NULL) {
        printf("\nImpossible d'ouvrir le fichier ressourcee.txt.\n");
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "id:%d nom:%s unite:%s quantite:%d prix:%.3f\n",
                t[i].id, t[i].nom, t[i].unite, t[i].quantite, t[i].prix);
    }
    fclose(f);
}
