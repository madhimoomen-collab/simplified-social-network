#include <stdlib.h>
#include "liste.h"

int liste_contient(const Noeud *tete, int id)
{
    for (; tete != NULL; tete = tete->suivant)
        if (tete->id == id)
            return 1;
    return 0;
}

int liste_ajouter(Noeud **tete, int id)
{
    if (liste_contient(*tete, id))
        return 0;

    Noeud *n = malloc(sizeof *n);
    if (n == NULL)
        return 0;
    n->id = id;
    n->suivant = *tete;
    *tete = n;
    return 1;
}

int liste_retirer(Noeud **tete, int id)
{
    while (*tete != NULL) {
        if ((*tete)->id == id) {
            Noeud *cible = *tete;
            *tete = cible->suivant;
            free(cible);
            return 1;
        }
        tete = &(*tete)->suivant;
    }
    return 0;
}

void liste_liberer(Noeud *tete)
{
    while (tete != NULL) {
        Noeud *suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}