# LEPL1503 - PROJET 3 - GROUPE W3

Structure du code
-----------------------------------------------------------------
(explication des différentes parties genre qu'estce que le dossier performance, etc)


Utilisation du makefile
-----------------------------------------------------------------

# Compilation
1) Compile le programme en mono thread et crée l'executable main
`make sp.c`

2) Compile le programme en multi thread et crée l'executable main_mt
`make sp_mt.c`

# Execute le code (print ou fichier de sortie)
1) `./main [OPTIONS] input_file` : obtenu avec `make sp.c`

2) `./main_mt [OPTIONS] input_file` : obtenu avec `make sp_mt.c`

OPTION : 
`-f output_file` : chemin vers le fichier qui contiendra le resultat (string)
`-n n_threads` : permet de choisir le nombre de thread qui exécuteront le programme (int)
`-v [true/false]` : autorise les messages de debug si la valeur donnée est true (booléen)

Exemple : 
1) Sans option
`./main graph/graph_01.bin`

2) Avec option
`./main -f result.bin -n 4 -v true graph/graph_01.bin`

# Clean les fichiers
`make clean`
Les fichiers qui sont supprimés sont :
Ceux qui ont l'extension `.o` ou `.out` dans le dossier principal ou le dossier `src/`
Ceux qui sont només `result` peut importe leur extension
Les fichiers main et main_mt utilisés pour executer le code

# Execute les tests
Lance les différents tests créés pour tester si le code est fonctonnel.

1) En mono thread :
`make test`

2) En multi threads :
`make mt_test`

# Commande supplémentaire

# Run
Enlève les fichiers créés précédemment s'il y en a puis compile le code en mono thread. Le fichier `result.bin` en ressort. Les tests sont ensuite effectués.

1) En mono thread :
`make run input=[PATH du fichier graph]`

2) En multi threads :
`make mt_run input=[PATH du fichier graph]`

# Print
Enlève les fichiers créés précédemment s'il y en a puis compile le code en mono thread. Ne créé pas de fichier sortant. Les tests sont ensuite effectués.

1) En mono thread :
`make print input=[PATH du fichier graph]` 

2) En multi threads :
`make mt_print input=[PATH du fichier graph]`


Membres du groupe
-----------------------------------------------------------------
ZANET Andrei
BETTE Jonas
GULDAL Karahan
SONNA Killian
NAVARRE Louis
BOUVENCOURT Thomas
SANCHEZ-RIVAS Xavier