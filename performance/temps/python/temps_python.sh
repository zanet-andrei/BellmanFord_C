#!/bin/bash

# Compile le programme en C
cd .. 
echo "resultat du test de perfomance linéraire (x nodes et 0.75*x liens): " > temps_execution.txt
for i in 1 2 3 4
do	
  echo -n $i", " >> temps_execution.txt
  for j in 1 2 3 4 5
  do
	# Exécute le programme et mesure le temps d'exécution
	start_time=$(date +%s.%N)
	python3 ./sp.py -f result.bin graph_lineaire/graph_lin_0$i.bin
	end_time=$(date +%s.%N)
	runtime=$(echo "$end_time - $start_time" | bc)
	# Écrit le temps d'exécution dans un fichier
	echo  -n $runtime ","&>> temps_execution.txt
	rm result.bin
  done
  echo "" >> temps_execution.txt
done

echo "resultat du test de perfomance aléatoire: " >> temps_execution.txt
for i in 1 2 3 4 5 6 7 8 9
do	
  echo -n $i", " >> temps_execution.txt
  for j in 1 2 3 4 5
  do
	# Exécute le programme et mesure le temps d'exécution
	start_time=$(date +%s.%N)
	python3 ./sp.py  -f result.bin graph/graph_0$i.bin
	end_time=$(date +%s.%N)
	runtime=$(echo "$end_time - $start_time" | bc)
	# Écrit le temps d'exécution dans un fichier
	echo  -n $runtime ","&>> temps_execution.txt
	rm result.bin
  done
  echo "" >> temps_execution.txt
done



