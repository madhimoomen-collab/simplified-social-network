#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include "liste.h"
#include "publication.h"

#define TAILLE_NOM 50

typedef struct Utilisateur {
    int id;
    char nom[TAILLE_NOM];
    Noeud *amis;
    Noeud *abonnements;
    Publication *publications;
    struct Utilisateur *gauche;
    struct Utilisateur *droite;
} Utilisateur;

/* Retourne 1 si ajouté, 0 si l'ID existe déjà ou si la mémoire manque */
int inserer_utilisateur(Utilisateur **racine, int id, const char *nom);
Utilisateur *rechercher_utilisateur(Utilisateur *racine, int id);
/* Retourne 1 si supprimé, 0 si introuvable */
int supprimer_utilisateur(Utilisateur **racine, int id);
/* Relations : retournent 1 si réussi, 0 sinon */
int ajouter_ami(Utilisateur *racine, int id1, int id2);
int retirer_ami(Utilisateur *racine, int id1, int id2);
int sabonner(Utilisateur *racine, int id, int cible);
int se_desabonner(Utilisateur *racine, int id, int cible);
void afficher_relations(Utilisateur *racine, int id);
void afficher_utilisateurs(const Utilisateur *racine);
void liberer_arbre(Utilisateur *racine);

#endif