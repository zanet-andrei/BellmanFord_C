#!/bin/bash

# Compile le programme en C
cd .. 
make sp
make sp_mt
echo "resultat du test de perfomance linéraire (x nodes et 0.75*x liens): " > performance/memo_mono.txt
for i in 1 2 3 4 5 6 7 8 9
do	
  echo -n $i", " >> performance/memo_mono.txt
  for j in 1 2 3 4 5
  do
	# Exécute l'algorithme avec la commande time
	/usr/bin/time -v ./main -f result.bin graph_lineaire/graph_lin_0$i.bin

	# Stocke la taille maximale de l'ensemble résident dans la variable x
	x=$( (/usr/bin/time -v ./main -f result.bin graph_lineaire/graph_lin_0$i.bin 2>&1) | grep "Maximum resident set size" | awk '{print $NF}' )

	# Écrit le memoire d'exécution dans un fichier
	echo  -n $x ","&>> performance/memo_mono.txt
	rm result.bin
  done
  echo "" >> performance/memo_mono.txt
done

echo "resultat du test de perfomance aléatoire: " >> performance/memo_mono.txt
for i in 1 2 3 4 5 6 7 8 9
do	
  echo -n $i", " >> performance/memo_mono.txt
  for j in 1 2 3 4 5
  do
	# Exécute l'algorithme avec la commande time
	/usr/bin/time -v ./main -f result.bin graph/graph_0$i.bin

	# Stocke la taille maximale de l'ensemble résident dans la variable x
	x=$( (/usr/bin/time -v ./main -f result.bin graph/graph_0$i.bin 2>&1) | grep "Maximum resident set size" | awk '{print $NF}' )

	# Écrit le memoire d'exécution dans un fichier
	echo  -n $x ","&>> performance/memo_mono.txt
	rm result.bin
  done
  echo "" >> performance/memo_mono.txt
done

echo "resultat : " > performance/memo_mono.txt
for t in 1 2 3 4
do 
	echo "resultat du test de perfomance linéraire (x nodes et 0.75*x liens) avec $t thread: " >> performance/memo_mono.txt
	for i in 1 2 3 4 5 6 7 8 9
	do	
	  echo -n $i", " >> performance/memo_mono.txt
	  for j in 1 2 3 4 5
	  do
		# Exécute l'algorithme avec la commande time
		/usr/bin/time -v ./main_mt -f result.bin graph_lineaire/graph_lin_0$i.bin -n $t

		# Stocke la taille maximale de l'ensemble résident dans la variable x
		x=$( (/usr/bin/time -v ./main -f result.bin graph_lineaire/graph_lin_0$i.bin 2>&1) | grep "Maximum resident set size" | awk '{print $NF}' )

		# Écrit le memoire d'exécution dans un fichierr
		echo  -n $x ","&>> performance/memo_mono.txt
		rm result.bin
	  done
	  echo "" >> performance/memo_mono.txt
	done
done

for t in 1 2 3 4
do 
	echo "resultat du test de perfomance aléatoire avec $t thread: " >> performance/memo_mono.txt
	for i in 1 2 3 4 5 6 7 8 9
	do	
	  echo -n $i", " >> performance/memo_mono.txt
	  for j in 1 2 3 4 5
	  do
		# Exécute l'algorithme avec la commande time
		/usr/bin/time -v ./main_mt -f result.bin graph/graph_0$i.bin -n $t

		# Stocke la taille maximale de l'ensemble résident dans la variable x
		x=$( (/usr/bin/time -v ./main -f result.bin graph/graph_0$i.bin 2>&1) | grep "Maximum resident set size" | awk '{print $NF}' )

		# Écrit le memoire d'exécution dans un fichier
		echo  -n $x ","&>> performance/memo_mono.txt
		rm result.bin
	  done
	  echo "" >> performance/memo_mono.txt
	done
done
