#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "fournisseur.h"

Node* createNode(Fournisseur data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode != NULL) {
        newNode->data = data;
        newNode->left = NULL;
        newNode->right = NULL;
    }
    return newNode;
}

void inserer(Node** root, Fournisseur data) {
    if (*root == NULL) {
        *root = createNode(data);
        return;
    }
    if (data.id < (*root)->data.id) {
        inserer(&((*root)->left), data);
    } else {
        inserer(&((*root)->right), data);
    }
}

void parcourirarbreinfixe(Node* root) {
    if (root != NULL) {
        parcourirarbreinfixe(root->left);
        printf("%-6d %-18s %-15s %-12d\n", root->data.id, root->data.nom, root->data.telephone, root->data.idressource);
        parcourirarbreinfixe(root->right);
    }
}

bool fournisseurexiste(Node* root, int idfn)
{
    if (root == NULL) {
        return false;
    }
    if (root->data.id == idfn) {
        return true;
    }
    if (idfn < root->data.id) {
        return fournisseurexiste(root->left, idfn);
    }
    return fournisseurexiste(root->right, idfn);
}

void ajouterFournisseur(Node** root)
{
    Fournisseur fn;
    printf("\nEntrer l'ID du fournisseur : ");
    scanf("%d", &fn.id);
    while (fournisseurexiste(*root, fn.id)) {
        printf("Le fournisseur %d existe deja. Entrer un autre ID : ", fn.id);
        scanf("%d", &fn.id);
    }
    printf("Entrer le nom du fournisseur : ");
    scanf("%19s", fn.nom);
    printf("Entrer le num de telephone : ");
    scanf("%14s", fn.telephone);
    printf("Entrer l'ID de la ressource fournie : ");
    scanf("%d", &fn.idressource);
    inserer(root, fn);
    printf("Fournisseur '%s' ajoute avec succes.\n", fn.nom);
}

void afficherFournisseurs(Node* root)
{
    if (root == NULL) {
        printf("\nAucun fournisseur enregistre.\n");
        return;
    }
    printf("%-8s %-15s %-15s %-12s\n", "ID", "Nom", "Telephone", "ID_Ressource");
    parcourirarbreinfixe(root);
}

void rechercherFournisseur(Node* root, int idfn)
{
    if (root == NULL) {
        printf("\nAucun fournisseur trouve avec l'ID %d.\n", idfn);
        return;
    }
    if (root->data.id == idfn) {
        printf("ID           : %d\n", root->data.id);
        printf("Nom          : %s\n", root->data.nom);
        printf("Telephone    : %s\n", root->data.telephone);
        printf("ID Ressource : %d\n", root->data.idressource);
        return;
    }
    if (idfn < root->data.id) {
        rechercherFournisseur(root->left, idfn);
    } else {
        rechercherFournisseur(root->right, idfn);
    }
}

void modifierFournisseur(Node* root, int idfn)
{
    if (root == NULL) {
        printf("\nAucun fournisseur trouve avec l'ID %d.\n", idfn);
        return;
    }
    if (root->data.id == idfn) {
        printf("\nModification du fournisseur '%s' (ID %d) :\n", root->data.nom, root->data.id);
        printf("Nouveau nom : ");
        scanf("%19s", root->data.nom);
        printf("Nouveau telephone : ");
        scanf("%14s", root->data.telephone);
        printf("Nouvel ID ressource : ");
        scanf("%d", &root->data.idressource);
        printf("Le fournisseur ID %d modifie avec succes.\n", idfn);
        return;
    }
    if (idfn < root->data.id) {
        modifierFournisseur(root->left, idfn);
    } else {
        modifierFournisseur(root->right, idfn);
    }
}

Node* trouverMin(Node* root)
{
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}


Node* chargerFournisseurs(void)
{
    Node* root = NULL;
    FILE* fp = fopen("fournisseur.txt", "r");
    if (fp == NULL) {
        printf("DEBUG : Impossible d'ouvrir fournisseur.txt !\n");
        return NULL;
    }

    Fournisseur fn;
    while (fscanf(fp, " id:%d nom:%19s telephone:%14s idressource:%d", &fn.id, fn.nom, fn.telephone, &fn.idressource) == 4) {
        inserer(&root, fn);
    }

    fclose(fp);
    return root;
}
void sauvegarderNoeud(Node* root, FILE* fp)
{
    if (root == NULL) {
        return;
    }
    fprintf(fp, "id:%d nom:%s telephone:%s idressource:%d\n",
            root->data.id,
            root->data.nom,
            root->data.telephone,
            root->data.idressource);
    sauvegarderNoeud(root->left, fp);
    sauvegarderNoeud(root->right, fp);
}
void sauvegarderFournisseurs(Node* root)
{
    FILE* fp = fopen("fournisseur.txt", "w");
    if (fp == NULL) {
        printf("Erreur d'ouverture du fichier fournisseur.txt !\n");
        return;
    }
    sauvegarderNoeud(root, fp);
    fclose(fp);
}
void supprimerFournisseur(Node** root, int idfn)
{
    if (*root == NULL) {
        return;
    }
    if (idfn < (*root)->data.id) {
        supprimerFournisseur(&((*root)->left), idfn);
    } else if (idfn > (*root)->data.id) {
        supprimerFournisseur(&((*root)->right), idfn);
    } else {
        if ((*root)->left == NULL) {
            Node* noeud = *root;
            *root = (*root)->right;
            free(noeud);
        } else if ((*root)->right == NULL) {
            Node* noeud = *root;
            *root = (*root)->left;
            free(noeud);
        } else {
            Node* noeud = trouverMin((*root)->right);
            (*root)->data = noeud->data;
            supprimerFournisseur(&((*root)->right), noeud->data.id);
        }
    }
}