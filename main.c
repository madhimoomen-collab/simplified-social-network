#include <stdio.h>
#include <string.h>
#include "utilisateur.h"

static int lire_ligne(const char *message, char *buf, int taille)
{
    printf("%s", message);
    fflush(stdout);
    if (fgets(buf, taille, stdin) == NULL)
        return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Retourne 0 seulement en fin d'entrée ; redemande si ce n'est pas un nombre */
static int lire_entier(const char *message, int *valeur)
{
    char buf[64];
    while (lire_ligne(message, buf, sizeof buf)) {
        if (sscanf(buf, "%d", valeur) == 1)
            return 1;
        printf("Nombre invalide.\n");
    }
    return 0;
}

int main(void)
{
    Utilisateur *racine = NULL;
    int choix, id;
    char nom[TAILLE_NOM];

    for (;;) {
        printf("\n1. Ajouter  2. Rechercher  3. Supprimer  4. Afficher  0. Quitter\n");
        if (!lire_entier("Choix : ", &choix) || choix == 0)
            break;

        if (choix == 4) {
            afficher_utilisateurs(racine);
            continue;
        }
        if (choix < 1 || choix > 3) {
            printf("Choix inconnu.\n");
            continue;
        }
        if (!lire_entier("ID : ", &id))
            break;

        if (choix == 1) {
            if (!lire_ligne("Nom : ", nom, sizeof nom))
                break;
            printf(inserer_utilisateur(&racine, id, nom) ? "Ajouté.\n" : "Échec : ID déjà utilisé.\n");
        } else if (choix == 2) {
            Utilisateur *u = rechercher_utilisateur(racine, id);
            if (u)
                printf("Trouvé : %s\n", u->nom);
            else
                printf("Introuvable.\n");
        } else {
            printf(supprimer_utilisateur(&racine, id) ? "Supprimé.\n" : "Introuvable.\n");
        }
    }

    liberer_arbre(racine);
    return 0;
}