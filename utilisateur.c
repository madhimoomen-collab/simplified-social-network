#include <stdio.h>
#include <stdlib.h>
#include "utilisateur.h"

/* Adresse du pointeur qui désigne (ou désignerait) le noeud cherché */
static Utilisateur **trouver_lien(Utilisateur **lien, int id)
{
    while (*lien != NULL && (*lien)->id != id)
        lien = id < (*lien)->id ? &(*lien)->gauche : &(*lien)->droite;
    return lien;
}

int inserer_utilisateur(Utilisateur **racine, int id, const char *nom)
{
    Utilisateur **lien = trouver_lien(racine, id);
    if (*lien != NULL)
        return 0;

    Utilisateur *u = calloc(1, sizeof *u);
    if (u == NULL)
        return 0;
    u->id = id;
    snprintf(u->nom, TAILLE_NOM, "%s", nom);
    *lien = u;
    return 1;
}

Utilisateur *rechercher_utilisateur(Utilisateur *racine, int id)
{
    return *trouver_lien(&racine, id);
}

int supprimer_utilisateur(Utilisateur **racine, int id)
{
    Utilisateur **lien = trouver_lien(racine, id);
    Utilisateur *cible = *lien;
    if (cible == NULL)
        return 0;

    if (cible->gauche == NULL) {
        *lien = cible->droite;
    } else if (cible->droite == NULL) {
        *lien = cible->gauche;
    } else {
        /* Deux fils : le successeur (min du sous-arbre droit) prend la place */
        Utilisateur **lien_succ = &cible->droite;
        while ((*lien_succ)->gauche != NULL)
            lien_succ = &(*lien_succ)->gauche;
        Utilisateur *succ = *lien_succ;
        *lien_succ = succ->droite;
        succ->gauche = cible->gauche;
        succ->droite = cible->droite;
        *lien = succ;
    }
    free(cible);
    return 1;
}

void afficher_utilisateurs(const Utilisateur *racine)
{
    if (racine == NULL)
        return;
    afficher_utilisateurs(racine->gauche);
    printf("  [%d] %s\n", racine->id, racine->nom);
    afficher_utilisateurs(racine->droite);
}

void liberer_arbre(Utilisateur *racine)
{
    if (racine == NULL)
        return;
    liberer_arbre(racine->gauche);
    liberer_arbre(racine->droite);
    free(racine);
}