#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "beneficiaire.h"

int chargerBeneficiaires(beneficiaire tab[]) {
    FILE *f;
    char ligne[300];
    int n = 0;

    f = fopen("beneficiaires.txt", "r");
    if (f == NULL) {
        return 0;
    }

    while (n < max_beneficiaire && fgets(ligne, sizeof(ligne), f) != NULL) {
        if (sscanf(ligne,
                   "ID benificiare: %d; Nom benificiare: %19[^;];Adresse :%29[^;];Num_tel :%8[^\n]",
                   &tab[n].id_b,
                   tab[n].nom_b,
                   tab[n].adresse_b,
                   tab[n].num_tel_b) == 4) {
            n++;
        }
    }

    fclose(f);
    return n;
}

bool est_numerique(char chaine[]) {
    if (chaine == NULL || chaine[0] == '\0') {
        return false;
    } else {
        for (int i = 0; chaine[i] != '\0'; i++)
            if (chaine[i] < '0' || chaine[i] > '9') {
                return false;
            }
    }
    return true;
}

bool est_valide(char chaine[]) {
    int i;
    if (chaine[0] == '\0') {
        return false;
    }
    for (i = 0; chaine[i] != '\0'; i++) {
        if (!((chaine[i] >= 'a' && chaine[i] <= 'z') || (chaine[i] >= 'A' && chaine[i] <= 'Z') || chaine[i] == ' '))
            return false;
    }
    return true;
}

int recherche_beneficiaire(beneficiaire tab[], int n, int id) {
    int i;
    for (i = 0; i < n; i++) {
        if (tab[i].id_b == id) {
            return i;
        }
    }
    return -1;
}

int ajout_benificiaire(beneficiaire tab[], int n) {
    beneficiaire b;
    FILE *f;
    if (n == max_beneficiaire) {
        printf("on a nombre de beneficiaires maximale\n");
        return n;
    } else {
        do {
            printf("donner l' id du benificiaire b:");
            scanf("%d", &b.id_b);
        } while (b.id_b <= 0 || recherche_beneficiaire(tab, n, b.id_b) != -1);

        do {
            printf("donner le nom du benificiaire b:");
            scanf(" %19[^\n]", b.nom_b);
        } while (est_valide(b.nom_b) == false);

        printf("donner l'adresse du benificiaire b:");
        scanf(" %29[^\n]", b.adresse_b);

        do {
            printf("donner le numero du telephone du benificiaire b:");
            scanf("%8s", b.num_tel_b);
        } while (est_numerique(b.num_tel_b) == false);

        tab[n] = b;
        n++;
        f = fopen("beneficiaires.txt", "a");
        if (f == NULL) {
            printf("Erreur d'ouverture du fichier !\n");
            return n;
        }
        fprintf(f, "ID benificiare: %d; Nom benificiare: %s;Adresse :%s;Num_tel :%s\n", b.id_b, b.nom_b, b.adresse_b, b.num_tel_b);
        fclose(f);
        printf("l'ajout du beneficiaire est affecté avec succes");
        return n;
    }
}

int supprimerbeneficiaire(beneficiaire tab[], int n) {
    int id, pos;
    if (n == 0) {
        printf("aucun beneficiaire\n");
        return n;
    }
    printf("Donner l'identifiant du beneficiaire a supprimer : ");
    scanf("%d", &id);

    pos = recherche_beneficiaire(tab, n, id);
    if (pos == -1) {
        printf("Beneficiaire introuvable !\n");
        return n;
    }

    for (int i = pos; i < n - 1; i++) {
        tab[i] = tab[i + 1];
    }

    n--;
    sauvegarderbeneficiaires(tab, n);
    printf("Beneficiaire supprime et sauvegarde avec succes !\n");
    return n;
}

void modifiernumeroBeneficiaire(beneficiaire tab[], int n) {
    int id, pos;
    char new_num_tel[9];

    do {
        printf("donner l' id du benificiaire b:");
        scanf("%d", &id);
    } while (id <= 0 || recherche_beneficiaire(tab, n, id) == -1);

    pos = recherche_beneficiaire(tab, n, id);
    if (pos == -1) {
        printf("Beneficiaire introuvable !\n");
        return;
    }
    do {
        printf("donner le numero du telephone du benificiaire b:");
        scanf("%8s", new_num_tel);
    } while (est_numerique(new_num_tel) == false);

    strcpy(tab[pos].num_tel_b, new_num_tel);
    sauvegarderbeneficiaires(tab, n);
    printf("numero modifiee avec succes !\n");
}

void modifierAdresse(beneficiaire tab[], int n) {
    int id, pos;
    char nouvelleAdresse[30];

    printf("Donner l'identifiant du beneficiaire : ");
    scanf("%d", &id);
    pos = recherche_beneficiaire(tab, n, id);

    if (pos == -1) {
        printf("Beneficiaire introuvable !\n");
        return;
    }

    printf("Donner la nouvelle adresse : ");
    scanf(" %29[^\n]", nouvelleAdresse);
    if (nouvelleAdresse[0] == '\0') {
        printf("Adresse invalide !\n");
        return;
    }

    strcpy(tab[pos].adresse_b, nouvelleAdresse);
    sauvegarderbeneficiaires(tab, n);
    printf("Adresse modifiee avec succes !\n");
}

void sauvegarderbeneficiaires(beneficiaire tab[], int n) {
    FILE *f;
    f = fopen("beneficiaires.txt", "w");
    if (f == NULL) {
        printf("Erreur d'ouverture du fichier !\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        fprintf(f, "ID benificiare: %d; Nom benificiare: %s;Adresse :%s;Num_tel :%s\n",
                tab[i].id_b,
                tab[i].nom_b,
                tab[i].adresse_b,
                tab[i].num_tel_b);
    }
    fclose(f);
}

void afficherbenificiaire(beneficiaire tab[], int n) {
    if (n == 0) {
        printf("Aucun beneficiaire enregistre.\n");
        return;
    }

    printf("\n%-5s %-20s %-30s %-12s\n", "ID", "Nom", "Adresse", "Telephone");
    for (int i = 0; i < n; i++) {
        printf("%-5d %-20s %-30s %-12s\n",
               tab[i].id_b, tab[i].nom_b, tab[i].adresse_b, tab[i].num_tel_b);
    }
}
