#ifndef RESSOURCE_H
#define RESSOURCE_H

#include <stdbool.h>

#ifndef RESSOURCE_STRUCT_DEFINED
#define RESSOURCE_STRUCT_DEFINED
typedef struct Ressource {
    int id;
    char nom[20];
    char unite[10];
    int quantite;
    float prix;
} Ressource;
#endif

bool ressource_existe(int idress);
void ajouterRessource();
void afficherRessources();
void supprimerRessource(int idressource);
void verifierRessource(int idressource);
void ajouter_quantite_Ressource();
void modifierPrixRessource();

#endif