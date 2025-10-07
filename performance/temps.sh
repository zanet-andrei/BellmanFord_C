#!/bin/bash

# Compile le programme en C
cd .. 
make sp
make sp_mt
echo "resultat du test de perfomance linéraire (x nodes et 0.75*x liens): " > performance/temps_execution_mono.txt
for i in 1 2 3 4 5 6 7 8 9
do	
  echo -n $i", " >> performance/temps_execution_mono.txt
  for j in 1 2 3 4 5
  do
	# Exécute le programme et mesure le temps d'exécution
	start_time=$(date +%s.%N)
	./main -f result.bin graph_lineaire/graph_lin_0$i.bin
	end_time=$(date +%s.%N)
	runtime=$(echo "$end_time - $start_time" | bc)
	# Écrit le temps d'exécution dans un fichier
	echo  -n $runtime ","&>> performance/temps_execution_mono.txt
	rm result.bin
  done
  echo "" >> performance/temps_execution_mono.txt
done

echo "resultat du test de perfomance aléatoire: " >> performance/temps_execution_mono.txt
for i in 1 2 3 4 5 6 7 8 9
do	
  echo -n $i", " >> performance/temps_execution_mono.txt
  for j in 1 2 3 4 5
  do
	# Exécute le programme et mesure le temps d'exécution
	start_time=$(date +%s.%N)
	./main -f result.bin graph/graph_0$i.bin
	end_time=$(date +%s.%N)
	runtime=$(echo "$end_time - $start_time" | bc)
	# Écrit le temps d'exécution dans un fichier
	echo  -n $runtime ","&>> performance/temps_execution_mono.txt
	rm result.bin
  done
  echo "" >> performance/temps_execution_mono.txt
done

echo "resultat " > performance/temps_execution_mt.txt
for t in 1 2 3 4
do
	echo "resultat du test de perfomance linéraire (x nodes et 0.75*x liens) avec $t thread: " >> performance/temps_execution_mt.txt
	for i in 1 2 3 4 5 6 7 8 9
	do	
	  echo -n $i", " >> performance/temps_execution_mt.txt
	  for j in 1 2 3 4 5
	  do
		# Exécute le programme et mesure le temps d'exécution
		start_time=$(date +%s.%N)
		./main_mt -f result.bin graph_lineaire/graph_lin_0$i.bin -n $t
		end_time=$(date +%s.%N)
		runtime=$(echo "$end_time - $start_time" | bc)
		# Écrit le temps d'exécution dans un fichier
		echo  -n $runtime ","&>> performance/temps_execution_mt.txt
		rm result.bin
	  done
	  echo "" >> performance/temps_execution_mt.txt
	done
done

for t in 1 2 3 4
do
	echo "resultat du test de perfomance aléatoire:  avec $t thread" >> performance/temps_execution_mt.txt
	for i in 1 2 3 4 5 6 7 8 9
	do	
	  echo -n $i", " >> performance/temps_execution_mt.txt
	  for j in 1 2 3 4 5
	  do
		# Exécute le programme et mesure le temps d'exécution
		start_time=$(date +%s.%N)
		./main_mt -f result.bin graph/graph_0$i.bin -n $t
		end_time=$(date +%s.%N)
		runtime=$(echo "$end_time - $start_time" | bc)
		# Écrit le temps d'exécution dans un fichier
		echo  -n $runtime ","&>> performance/temps_execution_mt.txt
		rm result.bin
	  done
	  echo "" >> performance/temps_execution_mt.txt
	done
done
