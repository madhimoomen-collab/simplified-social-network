#ifndef LISTE_H
#define LISTE_H

/* Liste chaînée d'IDs (amis ou abonnements) */
typedef struct Noeud {
    int id;
    struct Noeud *suivant;
} Noeud;

int liste_contient(const Noeud *tete, int id);
/* Retourne 1 si ajouté, 0 si déjà présent ou si la mémoire manque */
int liste_ajouter(Noeud **tete, int id);
/* Retourne 1 si retiré, 0 si absent */
int liste_retirer(Noeud **tete, int id);
void liste_liberer(Noeud *tete);

#endif