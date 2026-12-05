#ifndef DEMANDE_H
#define DEMANDE_H

#include <stdbool.h>
#include "ressource.h"

typedef struct {
    int idDemande;
    int idBeneficiaire;
    int idRessource;
    int quantite;
} Demande;

typedef struct NodeDemande {
    Demande val;
    struct NodeDemande *suiv;
} NodeDemande;

typedef struct {
    NodeDemande *tete;
    NodeDemande *queue;
} file;

typedef file FileFIFO; // Placé APRES la définition de file

file file_vide();
bool est_vide(file f);
void enfiler(file *f, Demande info);
Demande premier_elt(file f);
void defiler(file *f);
void afficher_demandes(file f);
int nombre_demande(file f);
file chargerDemandes(void);
void sauvegarderDemandes(file f);
void ajouterDemande(file *f);

bool estVide(FileFIFO *f);
void defiler_dist(FileFIFO *f, Demande *d);

bool verifierStockRessource(int idRessource, int quantiteDemandee, Ressource *r);
void deduireStock(int idRessource, int quantite);

#endif