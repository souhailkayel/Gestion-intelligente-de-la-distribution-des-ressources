#ifndef ALERTE_H
#define ALERTE_H

#include "fournisseur.h"


void modifierSeuilMinimal(int nouveauSeuil);

int recherchefournisseurressource(Node *root, int idressource);
void verifieralertestock(Node *root);

#endif