#include <stdio.h>
#include <string.h>
#include "fichiers.h"

#define F_UTILISATEURS "utilisateurs.bin"
#define F_RELATIONS "relations.txt"
#define F_PUBLICATIONS "publications.txt"

typedef void (*Ecrivain)(FILE *, const Utilisateur *);

/* Parcours préfixe : réinsérer dans cet ordre redonne le même arbre */
static void parcourir(FILE *f, const Utilisateur *u, Ecrivain ecrire)
{
    if (u == NULL)
        return;
    ecrire(f, u);
    parcourir(f, u->gauche, ecrire);
    parcourir(f, u->droite, ecrire);
}

static void ecrire_profil(FILE *f, const Utilisateur *u)
{
    fwrite(&u->id, sizeof u->id, 1, f);
    fwrite(u->nom, sizeof u->nom, 1, f);
}

/* De la fin vers le début, pour retrouver le même ordre au chargement */
static void ecrire_liste(FILE *f, char type, int id, const Noeud *n)
{
    if (n == NULL)
        return;
    ecrire_liste(f, type, id, n->suivant);
    fprintf(f, "%c %d %d\n", type, id, n->id);
}

static void ecrire_relations(FILE *f, const Utilisateur *u)
{
    ecrire_liste(f, 'A', u->id, u->amis);
    ecrire_liste(f, 'S', u->id, u->abonnements);
}

/* Du fond de la pile vers le sommet */
static void ecrire_pile(FILE *f, int id, const Publication *p)
{
    if (p == NULL)
        return;
    ecrire_pile(f, id, p->suivante);
    fprintf(f, "%d|%lu|%lld|%s\n", id, p->ordre, (long long)p->date, p->message);
}

static void ecrire_publications(FILE *f, const Utilisateur *u)
{
    ecrire_pile(f, u->id, u->publications);
}

/* Écrit dans un fichier temporaire puis remplace l'ancien */
static int sauvegarder(const char *chemin, const char *mode,
                       const Utilisateur *racine, Ecrivain ecrire)
{
    char tmp[64];
    snprintf(tmp, sizeof tmp, "%s.tmp", chemin);
    FILE *f = fopen(tmp, mode);
    if (f == NULL)
        return 0;
    parcourir(f, racine, ecrire);
    int erreur = ferror(f);
    if (fclose(f) != 0 || erreur)
        return 0;
    remove(chemin);
    return rename(tmp, chemin) == 0;
}

int sauvegarder_tout(const Utilisateur *racine)
{
    return sauvegarder(F_UTILISATEURS, "wb", racine, ecrire_profil)
         & sauvegarder(F_RELATIONS, "w", racine, ecrire_relations)
         & sauvegarder(F_PUBLICATIONS, "w", racine, ecrire_publications);
}

static void charger_utilisateurs(Utilisateur **racine)
{
    FILE *f = fopen(F_UTILISATEURS, "rb");
    if (f == NULL)
        return;
    int id;
    char nom[TAILLE_NOM];
    while (fread(&id, sizeof id, 1, f) == 1 && fread(nom, sizeof nom, 1, f) == 1) {
        nom[TAILLE_NOM - 1] = '\0';
        inserer_utilisateur(racine, id, nom);
    }
    fclose(f);
}

static void charger_relations(Utilisateur *racine)
{
    FILE *f = fopen(F_RELATIONS, "r");
    if (f == NULL)
        return;
    char type;
    int id, autre;
    while (fscanf(f, " %c %d %d", &type, &id, &autre) == 3) {
        Utilisateur *u = rechercher_utilisateur(racine, id);
        if (u != NULL && rechercher_utilisateur(racine, autre) != NULL)
            liste_ajouter(type == 'A' ? &u->amis : &u->abonnements, autre);
    }
    fclose(f);
}

static void charger_publications(Utilisateur *racine)
{
    FILE *f = fopen(F_PUBLICATIONS, "r");
    if (f == NULL)
        return;
    char ligne[TAILLE_MESSAGE + 80];
    while (fgets(ligne, sizeof ligne, f) != NULL) {
        int id, debut = 0;
        unsigned long ordre;
        long long date;
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (sscanf(ligne, "%d|%lu|%lld|%n", &id, &ordre, &date, &debut) == 3 && debut > 0)
            restaurer_publication(racine, id, ordre, (time_t)date, ligne + debut);
    }
    fclose(f);
}

void charger_tout(Utilisateur **racine)
{
    charger_utilisateurs(racine);
    charger_relations(*racine);
    charger_publications(*racine);
}