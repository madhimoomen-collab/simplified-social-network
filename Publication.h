#ifndef PUBLICATION_H
#define PUBLICATION_H

#include <time.h>

#define TAILLE_MESSAGE 200
#define TAILLE_FIL 10

struct Utilisateur;

/* Pile : la publication la plus récente est au sommet */
typedef struct Publication {
    unsigned long ordre;            /* numéro global : plus grand = plus récent */
    time_t date;
    char message[TAILLE_MESSAGE];
    struct Publication *suivante;
} Publication;

/* Retourne 1 si publié, 0 sinon */
int publier(struct Utilisateur *racine, int id, const char *message);
/* Utilisée au chargement : conserve le numéro et la date d'origine */
int restaurer_publication(struct Utilisateur *racine, int id, unsigned long ordre,
                          time_t date, const char *message);
void afficher_publications(struct Utilisateur *racine, int id);
/* Fusionne les publications des amis et des abonnements */
void afficher_fil(struct Utilisateur *racine, int id);
void liberer_publications(Publication *sommet);

#endif