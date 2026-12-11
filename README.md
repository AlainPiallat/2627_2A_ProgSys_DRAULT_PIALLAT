# TP ENSEA in the Shell

*Sylvain DRAULT & Alain PIALLAT*

## exercise 1

Pour cette exercice, le code c est le fichier [`enseash_1.c`](./enseash_1.c). Nous avons également créé un fichier [`enseash.h`](./enseash.h) qui contient les prototypes des fonctions utilisées dans le fichier [`enseash_1.c`](./enseash_1.c) et les textes afin de simplifier la lecture du code. Enfin, le fichier [`makefile`](./makefile) permet de compiler le code c en un exécutable nommé `enseash` avec la commande `make` et de supprimer les fichiers objets et l'exécutable avec la commande `make clean`.

On a également décidé de passer par une commande `terminal_output` pour les sortie système afin de pouvoir utiliser la commande d'affichage sans se soucier de la taille de la sortie. De plus on a ajouté une variable `prompt` booléenne pour savoir si on doit afficher le prompt ou non après le message.

## exercice 2

Pour cette exercice, le code c est le fichier [`enseash_2.c`](./enseash_2.c). Nous avons ajouté dans la fonction `main` une boucle infinie qui permet de lire les commandes entrées par l'utilisateur et de les exécuter. Pour l'instant on a ajouter la commande null, si rien n'est entré, alors l'entreé est juste un retour à la ligne, le programme affiche alors la date et l'heure actuelle, puis le prompt. On a également ajouté un cas par défaut qui affiche juste la commande entrée par l'utilisateur, puis le prompt.

## exercice 3

Pour cette exercice, le code c est le fichier [`enseash_3.c`](./enseash_3.c). On a ajouté la commande `exit` qui permet de quitter le shell. Si l'utilisateur entre cette commande, le programme affiche un message de sortie et quitte la boucle infinie, ce qui termine le programme. On a également ajouté la commande `EOF` (buffer vide) qui permet de quitter le shell de la même manière que la commande `exit` quand l'utilisateur appuie sur `Ctrl+D`.