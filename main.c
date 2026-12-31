#include <stdio.h>
#include <string.h>
#include "utilisateur.h"
#include "fichiers.h"
#include "suggestions.h"

#ifdef _WIN32
#include <windows.h>
#endif

static int lire_ligne(const char *message, char *buf, int taille)
{
    printf("%s", message);
    fflush(stdout);
    if (fgets(buf, taille, stdin) == NULL)
        return 0;
    if (strchr(buf, '\n') == NULL) {
        int c;   /* ligne trop longue : on jette le reste */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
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
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   /* affichage correct des accents */
#endif
    Utilisateur *racine = NULL;
    int choix, id, autre;
    char nom[TAILLE_NOM];
    char message[TAILLE_MESSAGE];

    charger_tout(&racine);

    for (;;) {
        printf("\n1. Ajouter  2. Rechercher  3. Supprimer  4. Afficher  0. Quitter\n"
               "5. Ajouter ami  6. Retirer ami  7. S'abonner  8. Se désabonner  9. Relations\n"
               "10. Publier  11. Ses publications  12. Fil d'actualité  13. Suggestions d'amis\n");
        if (!lire_entier("Choix : ", &choix) || choix == 0)
            break;

        if (choix == 4) {
            afficher_utilisateurs(racine);
            continue;
        }
        if (choix < 1 || choix > 13) {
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
        } else if (choix == 9) {
            afficher_relations(racine, id);
        } else if (choix == 10) {
            if (!lire_ligne("Message : ", message, sizeof message))
                break;
            printf(publier(racine, id, message) ? "Publié.\n" : "Échec : ID inconnu ou message vide.\n");
        } else if (choix == 11) {
            afficher_publications(racine, id);
        } else if (choix == 12) {
            afficher_fil(racine, id);
        } else if (choix == 13) {
            afficher_suggestions(racine, id);
        } else if (choix >= 5) {
            if (!lire_entier("Autre ID : ", &autre))
                break;
            int ok = choix == 5 ? ajouter_ami(racine, id, autre)
                   : choix == 6 ? retirer_ami(racine, id, autre)
                   : choix == 7 ? sabonner(racine, id, autre)
                   : se_desabonner(racine, id, autre);
            printf(ok ? "OK.\n" : "Échec : vérifiez les IDs et la relation.\n");
        } else {
            printf(supprimer_utilisateur(&racine, id) ? "Supprimé.\n" : "Introuvable.\n");
        }

        /* Sauvegarde automatique après une action qui peut modifier les données */
        if ((choix == 1 || choix == 3 || (choix >= 5 && choix <= 8) || choix == 10)
            && !sauvegarder_tout(racine))
            printf("Attention : la sauvegarde a échoué.\n");
    }

    liberer_arbre(racine);
    return 0;
}