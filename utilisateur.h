#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#define TAILLE_NOM 50

typedef struct Utilisateur {
    int id;
    char nom[TAILLE_NOM];
    struct Utilisateur *gauche;
    struct Utilisateur *droite;
} Utilisateur;

/* Retourne 1 si ajouté, 0 si l'ID existe déjà ou si la mémoire manque */
int inserer_utilisateur(Utilisateur **racine, int id, const char *nom);
Utilisateur *rechercher_utilisateur(Utilisateur *racine, int id);
/* Retourne 1 si supprimé, 0 si introuvable */
int supprimer_utilisateur(Utilisateur **racine, int id);
void afficher_utilisateurs(const Utilisateur *racine);
void liberer_arbre(Utilisateur *racine);

#endif