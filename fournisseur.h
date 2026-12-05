#ifndef FOURNISSEUR_H
#define FOURNISSEUR_H

#include <stdbool.h>

typedef struct {
    int id;
    char nom[20];
    char telephone[15];
    int idressource;
} Fournisseur;

typedef struct Node {
    Fournisseur data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(Fournisseur data);
void inserer(Node** root, Fournisseur data);
void parcourirarbreinfixe(Node* root);

bool fournisseurexiste(Node* root, int idfn);
void ajouterFournisseur(Node** root);
void afficherFournisseurs(Node* root);
void rechercherFournisseur(Node* root, int idfn);
void modifierFournisseur(Node* root, int idfn);
Node* trouverMin(Node* root);
void supprimerFournisseur(Node** root, int idfn);
void sauvegarderFournisseurs(Node* root);
Node* chargerFournisseurs(void);

#endif