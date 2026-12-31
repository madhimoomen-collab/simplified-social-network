#ifndef FICHIERS_H
#define FICHIERS_H

#include "utilisateur.h"

/* Retourne 1 si les trois fichiers ont été écrits, 0 sinon */
int sauvegarder_tout(const Utilisateur *racine);
/* Un fichier absent est ignoré (premier lancement) */
void charger_tout(Utilisateur **racine);

#endif