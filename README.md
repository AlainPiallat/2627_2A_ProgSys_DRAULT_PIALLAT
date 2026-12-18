# TP ENSEA in the Shell

*Sylvain DRAULT & Alain PIALLAT*

## exercise 1

Pour cette exercice, le code c est le fichier [`enseash_1.c`](./enseash_1.c). Nous avons également créé un fichier [`enseash.h`](./enseash.h) qui contient les prototypes des fonctions utilisées dans le fichier [`enseash_1.c`](./enseash_1.c) et les textes afin de simplifier la lecture du code. Enfin, le fichier [`makefile`](./makefile) permet de compiler le code c en un exécutable nommé `enseash` avec la commande `make` et de supprimer les fichiers objets et l'exécutable avec la commande `make clean`.

On a également décidé de passer par une commande `terminal_output` pour les sortie système afin de pouvoir utiliser la commande d'affichage sans se soucier de la taille de la sortie. De plus on a ajouté une variable `prompt` booléenne pour savoir si on doit afficher le prompt ou non après le message.

## exercice 2

Pour cette exercice, le code c est le fichier [`enseash_2.c`](./enseash_2.c). Nous avons ajouté dans la fonction `main` une boucle infinie qui permet de lire les commandes entrées par l'utilisateur et de les exécuter. Pour l'instant on a ajouter la commande null, si rien n'est entré, alors l'entreé est juste un retour à la ligne, le programme affiche alors la date et l'heure actuelle, puis le prompt. On a également ajouté un cas par défaut qui affiche juste la commande entrée par l'utilisateur, puis le prompt.

## exercice 3

Pour cette exercice, le code c est le fichier [`enseash_3.c`](./enseash_3.c). On a ajouté la commande `exit` qui permet de quitter le shell. Si l'utilisateur entre cette commande, le programme affiche un message de sortie et quitte la boucle infinie, ce qui termine le programme. On a également ajouté la commande `EOF` (buffer vide) qui permet de quitter le shell de la même manière que la commande `exit` quand l'utilisateur appuie sur `Ctrl+D`.

## exercice 4

Pour cette exercice, le code c est le fichier [`enseash_4.c`](./enseash_4.c). Maintenant, l'exécution est faite dans des processus fils. On a utilisé la fonction `fork` pour créer un processus fils qui exécute la commande entrée par l'utilisateur. Le processus père attend que le processus fils se termine avant de continuer à lire les commandes. On a également modifié le prompt et créé une nouvelle commande `terminal_prompt` dédiée qui permet de personnaliser le prompt avec un argument, dans la boucle infinie, on regarde le retour du fils (exit ou signal) pour l'afficher dans le prompt. La commande `signal` a été implémentée elle tue son processus fils avec un signal `SIGUSR1`, qui est capté par le processus père, qui affiche alors le signal reçu dans le prompt.

## exercice 5

Pour cette exercice, le code c est le fichier [`enseash_5.c`](./enseash_5.c). On a modifié le prompt pour afficher le temps d'exécution du processus fils. On a ajouté la commande `wait` qui permet au processus père d'attendre 5 secondes avant de continuer à lire les commandes. On a utilisé la fonction `sleep` pour faire cette pause de 5 secondes. Le processus père affiche un message indiquant qu'il attend 5 secondes avant de continuer. Cela nous permet de tester le retour du temps d'exécution des programmes. 

## exercice 6

Pour cette exercice, le code c est le fichier [`enseash_6.c`](./enseash_6.c). On a ajouté une fonction `argument_parsing` qui permet de parser les arguments entrés par l'utilisateur. On a utilisé la fonction `strtok` pour séparer les mots (séparés par des espaces ou des retours à la ligne), on supprime les mots vides et on stocke les mots dans un tableau de chaînes de caractères. On a également ajouté la commande `hostname` qui avec l'option `-i` permet d'afficher l'adresse IP de la machine, sans option, elle affiche le nom de la machine et avec l'option `-h` ou `--help`, elle affiche un message d'aide. On a utilisé la fonction `gethostname` pour récupérer le nom de la machine et la fonction `ioctl` en s'appuyant sur le code disponible ici : [https://gist.github.com/libesz/ce56af3c8c324b11a4aa#file-get_ip_from_nic-c-L30](https://gist.github.com/libesz/ce56af3c8c324b11a4aa#file-get_ip_from_nic-c-L30) pour récupérer l'adresse IP de la machine. On a également ajouté un message d'erreur si l'utilisateur entre une commande inconnue.