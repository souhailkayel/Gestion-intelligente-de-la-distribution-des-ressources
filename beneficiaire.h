#ifndef BENEFICIAIRE_H
#define BENEFICIAIRE_H

#include <stdbool.h>

#define max_beneficiaire 200

typedef struct {
    int id_b;
    char nom_b[20];
    char adresse_b[30];
    char num_tel_b[9];
} beneficiaire;

void sauvegarderbeneficiaires(beneficiaire tab[], int n);
int chargerBeneficiaires(beneficiaire tab[]);
bool est_numerique(char chaine[]);
bool est_valide(char chaine[]);
int recherche_beneficiaire(beneficiaire tab[], int n, int id);
int ajout_benificiaire(beneficiaire tab[], int n);
int supprimerbeneficiaire(beneficiaire tab[], int n);
void modifiernumeroBeneficiaire(beneficiaire tab[], int n);
void modifierAdresse(beneficiaire tab[], int n);
void afficherbenificiaire(beneficiaire tab[], int n);


#endif
