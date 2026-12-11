# TP ENSEA in the Shell

*Sylvain DRAULT & Alain PIALLAT*

## exercise 1

Pour cette exercice, le code c est le fichier [`enseash_1.c`](./enseash_1.c). Nous avons également créé un fichier [`enseash.h`](./enseash.h) qui contient les prototypes des fonctions utilisées dans le fichier [`enseash_1.c`](./enseash_1.c) et les textes afin de simplifier la lecture du code. Enfin, le fichier [`makefile`](./makefile) permet de compiler le code c en un exécutable nommé `enseash` avec la commande `make` et de supprimer les fichiers objets et l'exécutable avec la commande `make clean`.

On a également décidé de passer par une commande `terminal_output` pour les sortie système afin de pouvoir utiliser la commande d'affichage sans se soucier de la taille de la sortie. De plus on a ajouté une variable `prompt` booléenne pour savoir si on doit afficher le prompt ou non après le message.
