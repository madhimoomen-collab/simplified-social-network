#ifndef SUGGESTIONS_H
#define SUGGESTIONS_H

#include "utilisateur.h"

#define MAX_SUGGESTIONS 5

/* Propose les amis d'amis, triés par nombre d'amis en commun */
void afficher_suggestions(Utilisateur *racine, int id);

#endif