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

/* Retire un ID des listes de tous les utilisateurs */
static void purger_id(Utilisateur *racine, int id)
{
    if (racine == NULL)
        return;
    liste_retirer(&racine->amis, id);
    liste_retirer(&racine->abonnements, id);
    purger_id(racine->gauche, id);
    purger_id(racine->droite, id);
}

static void liberer_utilisateur(Utilisateur *u)
{
    liste_liberer(u->amis);
    liste_liberer(u->abonnements);
    liberer_publications(u->publications);
    free(u);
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
    liberer_utilisateur(cible);
    purger_id(*racine, id);
    return 1;
}

/* L'amitié est réciproque : on met à jour les deux listes */
int ajouter_ami(Utilisateur *racine, int id1, int id2)
{
    Utilisateur *a = rechercher_utilisateur(racine, id1);
    Utilisateur *b = rechercher_utilisateur(racine, id2);
    if (a == NULL || b == NULL || a == b || !liste_ajouter(&a->amis, id2))
        return 0;
    if (!liste_ajouter(&b->amis, id1)) {
        liste_retirer(&a->amis, id2);
        return 0;
    }
    return 1;
}

int retirer_ami(Utilisateur *racine, int id1, int id2)
{
    Utilisateur *a = rechercher_utilisateur(racine, id1);
    Utilisateur *b = rechercher_utilisateur(racine, id2);
    if (a == NULL || b == NULL || !liste_retirer(&a->amis, id2))
        return 0;
    liste_retirer(&b->amis, id1);
    return 1;
}

/* L'abonnement est à sens unique */
int sabonner(Utilisateur *racine, int id, int cible)
{
    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (u == NULL || id == cible || rechercher_utilisateur(racine, cible) == NULL)
        return 0;
    return liste_ajouter(&u->abonnements, cible);
}

int se_desabonner(Utilisateur *racine, int id, int cible)
{
    Utilisateur *u = rechercher_utilisateur(racine, id);
    return u != NULL && liste_retirer(&u->abonnements, cible);
}

static void afficher_liste(Utilisateur *racine, const char *titre, const Noeud *n)
{
    printf("%s :\n", titre);
    if (n == NULL)
        printf("  (aucun)\n");
    for (; n != NULL; n = n->suivant) {
        Utilisateur *u = rechercher_utilisateur(racine, n->id);
        if (u != NULL)
            printf("  [%d] %s\n", u->id, u->nom);
    }
}

void afficher_relations(Utilisateur *racine, int id)
{
    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (u == NULL) {
        printf("Introuvable.\n");
        return;
    }
    afficher_liste(racine, "Amis", u->amis);
    afficher_liste(racine, "Abonnements", u->abonnements);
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
    liberer_utilisateur(racine);
}