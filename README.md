# Gestion de Réseau Social Simplifié

Application console en C qui simule un réseau social : utilisateurs, amis, abonnements, publications et fil d'actualité.

Projet de programmation C avancée, ENSI, 2025-2026.

## Fonctionnalités

- Ajouter, rechercher, supprimer et afficher des utilisateurs
- Amitié (réciproque) et abonnement (à sens unique)
- Publier des messages et consulter ses publications
- Fil d'actualité : les 10 publications les plus récentes des amis et abonnements
- Sauvegarde automatique et chargement au démarrage
- **Tâche supplémentaire** : suggestions d'amis selon le nombre d'amis en commun

## Compilation et exécution

```bash
gcc -Wall -Wextra main.c utilisateur.c liste.c publication.c fichiers.c suggestions.c -o reseau
./reseau          # Windows : .\reseau.exe
```

## Menu

| Choix | Action | Choix | Action |
|---|---|---|---|
| 1 | Ajouter un utilisateur | 8 | Se désabonner |
| 2 | Rechercher | 9 | Afficher les relations |
| 3 | Supprimer | 10 | Publier |
| 4 | Afficher tous | 11 | Voir ses publications |
| 5 | Ajouter un ami | 12 | Fil d'actualité |
| 6 | Retirer un ami | 13 | Suggestions d'amis |
| 7 | S'abonner | 0 | Quitter |

## Structures de données

| Structure | Utilisation |
|---|---|
| Arbre binaire de recherche | Utilisateurs, indexés par ID |
| Listes chaînées | Amis et abonnements de chaque utilisateur |
| Pile (liste chaînée) | Publications, la plus récente au sommet |

## Organisation du code

| Fichiers | Rôle |
|---|---|
| `main.c` | Menu et saisie |
| `utilisateur.h/.c` | Arbre et relations |
| `liste.h/.c` | Liste chaînée d'IDs |
| `publication.h/.c` | Publications et fil d'actualité |
| `fichiers.h/.c` | Sauvegarde et chargement |
| `suggestions.h/.c` | Suggestions d'amis |

## Fichiers de données

- `utilisateurs.bin` : profils, écrits en parcours préfixe pour reconstruire le même arbre
- `relations.txt` : une relation par ligne, `A id ami` ou `S id cible`
- `publications.txt` : `id|ordre|date|message`

## Choix techniques

- La suppression d'un utilisateur retire aussi son ID des listes des autres.
- Le fil compare uniquement les sommets des piles, déjà triées par date.
- La sauvegarde passe par un fichier temporaire avant de remplacer l'ancien.

## Limites

- Nom limité à 49 octets et message à 199 octets (un caractère accentué en occupe 2).
- L'arbre n'est pas équilibré : des IDs insérés dans l'ordre le transforment en liste.