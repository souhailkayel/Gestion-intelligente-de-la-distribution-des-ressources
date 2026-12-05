#ifndef STATISTIQUE_H
#define STATISTIQUE_H

#include "distribution.h"
#include "ressource.h"

typedef struct NoeudPile {
    Distribution data;
    struct NoeudPile *suivant;
} NoeudPile;

NoeudPile* chargerPileDistributions();
void statsStock();
void statsDistributionsGlobales(NoeudPile *sommet);
void moyenneDistribueeUneressouurce(NoeudPile *sommet, int idresssourcee);
void meilleursBeneficiaires(NoeudPile *sommet);
void stat_ressouece_prix(NoeudPile *sommet);

#endif