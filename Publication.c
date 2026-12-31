#include <stdio.h>
#include <stdlib.h>
#include "utilisateur.h"

static unsigned long prochain_ordre = 1;

int restaurer_publication(Utilisateur *racine, int id, unsigned long ordre,
                          time_t date, const char *message)
{
    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (u == NULL || message[0] == '\0')
        return 0;

    Publication *p = malloc(sizeof *p);
    if (p == NULL)
        return 0;
    p->ordre = ordre;
    p->date = date;
    snprintf(p->message, TAILLE_MESSAGE, "%s", message);
    p->suivante = u->publications;   /* empiler */
    u->publications = p;

    if (ordre >= prochain_ordre)
        prochain_ordre = ordre + 1;
    return 1;
}

int publier(Utilisateur *racine, int id, const char *message)
{
    return restaurer_publication(racine, id, prochain_ordre, time(NULL), message);
}

static void afficher_une(const char *auteur, const Publication *p)
{
    char date[32];
    strftime(date, sizeof date, "%d/%m/%Y %H:%M", localtime(&p->date));
    printf("  [%s] %s : %s\n", date, auteur, p->message);
}

void afficher_publications(Utilisateur *racine, int id)
{
    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (u == NULL) {
        printf("Introuvable.\n");
        return;
    }
    if (u->publications == NULL)
        printf("  (aucune publication)\n");
    for (const Publication *p = u->publications; p != NULL; p = p->suivante)
        afficher_une(u->nom, p);
}

typedef struct {
    const char *auteur;
    const Publication *courante;
} Source;

static size_t longueur(const Noeud *n)
{
    size_t total = 0;
    for (; n != NULL; n = n->suivant)
        total++;
    return total;
}

void afficher_fil(Utilisateur *racine, int id)
{
    Utilisateur *u = rechercher_utilisateur(racine, id);
    if (u == NULL) {
        printf("Introuvable.\n");
        return;
    }

    size_t max = longueur(u->amis) + longueur(u->abonnements);
    Source *sources = max ? malloc(max * sizeof *sources) : NULL;
    if (max && sources == NULL) {
        printf("Mémoire insuffisante.\n");
        return;
    }

    /* Une source par personne suivie, sans doublon (ami ET abonnement) */
    size_t nb = 0;
    const Noeud *listes[2] = { u->amis, u->abonnements };
    for (int i = 0; i < 2; i++) {
        for (const Noeud *n = listes[i]; n != NULL; n = n->suivant) {
            if (i == 1 && liste_contient(u->amis, n->id))
                continue;
            Utilisateur *v = rechercher_utilisateur(racine, n->id);
            if (v != NULL) {
                sources[nb].auteur = v->nom;
                sources[nb].courante = v->publications;
                nb++;
            }
        }
    }

    /* Fusion : à chaque tour, on prend le sommet le plus récent */
    int affichees = 0;
    while (affichees < TAILLE_FIL) {
        Source *meilleure = NULL;
        for (size_t i = 0; i < nb; i++)
            if (sources[i].courante != NULL &&
                (meilleure == NULL || sources[i].courante->ordre > meilleure->courante->ordre))
                meilleure = &sources[i];
        if (meilleure == NULL)
            break;
        afficher_une(meilleure->auteur, meilleure->courante);
        meilleure->courante = meilleure->courante->suivante;
        affichees++;
    }
    if (affichees == 0)
        printf("  (fil vide)\n");
    free(sources);
}

void liberer_publications(Publication *sommet)
{
    while (sommet != NULL) {
        Publication *suivante = sommet->suivante;
        free(sommet);
        sommet = suivante;
    }
}