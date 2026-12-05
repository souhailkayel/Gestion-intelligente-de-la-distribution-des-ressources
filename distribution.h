#ifndef DISTRIBUTION_H
#define DISTRIBUTION_H

#include <stdbool.h>
#include "demande.h"

typedef struct Distribution {
    int id;
    int idDemande;
    int idRessource;
    char beneficiaire[20];
    int quantite;
    char date[15];
} Distribution;

bool verifier_distribution_affecter(int idDist);

void enregistrer_distribution(
    int idDemande,
    int idRes,
    char beneficiaire[20],
    int quantite,
    char dateDist[15]
);

void distribuer_demande(FileFIFO *f);

void afficher_distributions(void);

void Distribution_de_ressource_specifique(int idress);

#endif
