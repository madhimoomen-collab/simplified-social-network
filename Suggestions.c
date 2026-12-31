#include <stdio.h>
#include <stdlib.h>
#include "suggestions.h"

typedef struct {
    const Utilisateur *u;
    int communs;
} Suggestion;

static size_t compter(const Utilisateur *r)
{
    return r == NULL ? 0 : 1 + compter(r->gauche) + compter(r->droite);
}

static void collecter(const Utilisateur *candidat, const Utilisateur *moi,
                      Suggestion *tab, size_t *nb)
{
    if (candidat == NULL)
        return;
    collecter(candidat->gauche, moi, tab, nb);

    /* On exclut soi-même et les personnes déjà amies */
    if (candidat != moi && !liste_contient(moi->amis, candidat->id)) {
        int communs = 0;
        for (const Noeud *n = moi->amis; n != NULL; n = n->suivant)
            communs += liste_contient(candidat->amis, n->id);
        if (communs > 0) {
            tab[*nb].u = candidat;
            tab[*nb].communs = communs;
            (*nb)++;
        }
    }

    collecter(candidat->droite, moi, tab, nb);
}

/* Plus d'amis en commun d'abord, puis par ID croissant */
static int comparer(const void *a, const void *b)
{
    const Suggestion *x = a, *y = b;
    if (x->communs != y->communs)
        return y->communs - x->communs;
    return (x->u->id > y->u->id) - (x->u->id < y->u->id);
}

void afficher_suggestions(Utilisateur *racine, int id)
{
    Utilisateur *moi = rechercher_utilisateur(racine, id);
    if (moi == NULL) {
        printf("Introuvable.\n");
        return;
    }

    Suggestion *tab = malloc(compter(racine) * sizeof *tab);
    if (tab == NULL) {
        printf("Mémoire insuffisante.\n");
        return;
    }
    size_t nb = 0;
    collecter(racine, moi, tab, &nb);
    qsort(tab, nb, sizeof *tab, comparer);

    if (nb == 0)
        printf("  (aucune suggestion)\n");
    for (size_t i = 0; i < nb && i < MAX_SUGGESTIONS; i++)
        printf("  [%d] %s : %d ami(s) en commun\n",
               tab[i].u->id, tab[i].u->nom, tab[i].communs);
    free(tab);
}