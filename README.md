*Ce projet a été créé dans le cadre du cursus 42 par lscheirm.*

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

Pour tester la fonction, vous pouvez compiler avec un `main` qui ouvre un fichier et appelle `get_next_line` en boucle :

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c
./a.out
```

---

## Algorithme

J'utilise comme buffer la variable statique. Je concatène dans une variable temporaire le contenu du buffer et le contenu de cette ligne temporaire au fil des exécutions, en recherchant dans cette concaténation un `\n`. Si je le trouve, je place des `\0` dans cette ligne temporaire pour éviter les fuites mémoire et pour retourner la bonne ligne.

Je fais en sorte de copier ce qui se trouve après le `\n` dans le buffer : je copie ce contenu au début du buffer en le terminant par un `\0`, afin de conserver le reste pour le prochain appel et de l'utiliser pour faire apparaître la prochaine ligne.

Je vérifie bien après chaque appel de `read` s'il y a eu une erreur en vérifiant si la valeur retournée vaut `-1`, et en libérant la mémoire le cas échéant. Enfin, je retourne bien une chaîne qui ne se termine pas par `\n` s'il n'y en a pas, en retournant ce qui reste dans le buffer.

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
