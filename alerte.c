#include <stdio.h>
#include "alerte.h"
#include "ressource.h"
int SEUIL_MINIMAL = 20;
void modifierSeuilMinimal(int nouveauSeuil)
{
    if (nouveauSeuil < 0) {
        printf("Erreur : le seuil minimal ne peut pas etre negatif.\n");
        return;
    }
    SEUIL_MINIMAL = nouveauSeuil;
    printf("Le seuil minimal a ete mis a jour : %d\n", SEUIL_MINIMAL);
}
int recherchefournisseurressource(Node *root, int idressource)
{
    int n = 0;
    if (root == NULL)
        return 0;
    n += recherchefournisseurressource(root->left, idressource);
    if (root->data.idressource == idressource) {
        printf("\nFournisseur trouve :\n");
        printf("ID          : %d\n", root->data.id);
        printf("Nom         : %s\n", root->data.nom);
        printf("Telephone   : %s\n", root->data.telephone);
        n++;
    }
    n += recherchefournisseurressource(root->right, idressource);
    return n;
}

void verifieralertestock(Node *root)
{
    FILE *f = fopen("ressourcee.txt", "r");
    Ressource r;
    int n;
    if (f == NULL) {
        printf("impossible d'ouvrir le fichier.\n");
        return;
    }
    while (fscanf(f, " id:%d nom:%19s unite:%9s quantite:%d prix:%f", &r.id, r.nom, r.unite, &r.quantite, &r.prix) == 5) {
        if (r.quantite <= SEUIL_MINIMAL) {
            printf("\nRessource : %s\n", r.nom);
            printf("Quantite disponible : %d %s\n", r.quantite, r.unite);
            printf("Seuil minimal : %d\n", SEUIL_MINIMAL);
            printf("Veuillez charger le stock !\n");
            printf("\n--- Fournisseurs disponibles ---\n");
            n = recherchefournisseurressource(root, r.id);
            if (n == 0) {
                printf("aucun fournisseur disponible\n");
            }
        }
    }
    fclose(f);
}