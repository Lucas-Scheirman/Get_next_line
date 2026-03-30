*This project has been created as part of the 42 curriculum by [ton_login].*

# get_next_line

## Description

`get_next_line` est une fonction C qui lit et retourne, appel après appel, une ligne depuis un file descriptor. L'objectif est de pouvoir lire un fichier (ou l'entrée standard) ligne par ligne, sans lire l'intégralité du fichier d'un coup.

Ce projet introduit un concept fondamental du C : les **variables statiques**, qui permettent à une fonction de conserver un état entre ses différents appels.

La fonction retourne la ligne lue (incluant le `\n` si présent), ou `NULL` en fin de fichier ou en cas d'erreur.

---

## Instructions

### Compilation

La taille du buffer est définie à la compilation via le flag `-D BUFFER_SIZE=n` :

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

Si le flag n'est pas fourni, une valeur par défaut sera utilisée (définie dans `get_next_line.h`).

### Utilisation

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("fichier.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Fichiers à soumettre

| Fichier                    | Rôle                                      |
|---------------------------|-------------------------------------------|
| `get_next_line.c`         | Fonction principale                       |
| `get_next_line_utils.c`   | Fonctions utilitaires                     |
| `get_next_line.h`         | Header (prototype + define BUFFER_SIZE)   |

---

## Algorithme

### Principe général

L'algorithme repose sur une **variable statique** (`stash`) qui conserve le contenu lu mais pas encore retourné entre les appels successifs à `get_next_line`.

### Étapes détaillées

1. **Lecture dans le buffer** : À chaque appel, `read()` lit au plus `BUFFER_SIZE` octets depuis le file descriptor et stocke le résultat dans un buffer temporaire.

2. **Accumulation dans la variable statique** : Le contenu du buffer est concaténé à la variable statique `stash` via `ft_strjoin`, qui alloue une nouvelle chaîne combinant l'ancien contenu et le nouveau. Ce mécanisme est nécessaire car une seule lecture peut ne pas suffire pour atteindre un `\n`.

3. **Détection du `\n`** : Après chaque `read`, on vérifie si `stash` contient un caractère `\n`. Dès qu'il est trouvé, on arrête de lire.

4. **Extraction de la ligne** : Une fois le `\n` détecté (ou la fin de fichier atteinte), on copie la portion de `stash` jusqu'au `\n` inclus grâce à `ft_substr` (ou équivalent). C'est cette chaîne qui est retournée.

5. **Mise à jour de la variable statique** : Le contenu déjà retourné est retiré de `stash` via `ft_memmove` (ou une recopie équivalente), afin que le prochain appel reprenne là où le précédent s'est arrêté, sans redondance.

6. **Fin de fichier** : Quand `read` retourne 0 et qu'il ne reste rien dans `stash`, la fonction retourne `NULL`.

### Justification des choix

- **Variable statique** : c'est le seul moyen autorisé (sans variable globale) de conserver un état persistant entre les appels.
- **Concaténation progressive** : puisque le `\n` peut se trouver à cheval sur deux lectures, il est indispensable d'accumuler les lectures avant de trancher.
- **Lecture minimale** : on s'arrête dès qu'un `\n` est trouvé dans `stash`, conformément à la contrainte du sujet de lire le moins possible à chaque appel.
- **Gestion des `free`** : chaque `strjoin` alloue une nouvelle chaîne ; l'ancienne doit être libérée immédiatement pour éviter les fuites mémoire. De même, en cas de retour `-1` de `read` ou de `malloc` échoué, `stash` est libéré et mis à `NULL`.

---

## Resources

### Documentation et références

- [man read(2)](https://man7.org/linux/man-pages/man2/read.2.html) — appel système de lecture
- [man open(2)](https://man7.org/linux/man-pages/man2/open.2.html) — ouverture d'un file descriptor
- [Static variables in C — GeeksForGeeks](https://www.geeksforgeeks.org/static-variables-in-c/) — explication des variables statiques
- [File descriptors — Wikipedia](https://en.wikipedia.org/wiki/File_descriptor) — concept de file descriptor

### Utilisation de l'IA

L'IA (Claude / ChatGPT) a été utilisée de manière encadrée, en complément du raisonnement personnel, sur les aspects suivants :

- **Concepts théoriques** : compréhension du système de buffer, de `BUFFER_SIZE`, des limites liées aux grandes et petites valeurs, du fonctionnement de `read` avec `ssize_t`, et du concept de variable statique en C.
- **Syntaxe Markdown** : apprentissage de la rédaction de fichiers README.
- **Gestion mémoire** : identification de fuites mémoire (cas des retours `-1` et `0` de `read`, `free` au bon moment).

La démarche adoptée a été la suivante : coder d'abord de façon autonome, utiliser l'IA pour vérifier la compréhension ou débloquer un concept précis, puis **supprimer le code et le réécrire de mémoire** pour s'assurer de l'avoir réellement assimilé. L'IA n'a jamais été utilisée pour générer du code à soumettre directement.
