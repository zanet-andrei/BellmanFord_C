#!/bin/bash

# Compile le programme en C
cd .. 
for i in 1 2 3 4
do	
  sudo powertop --time=10 --csv=lineaire_c_0$i.csv
  for j in 1 2 3 4 5
  do	
  	python3 sp.py -f result_py.bin graph_lineaire/graph_lin_0$i.bin	
	rm result_py.bin
  done
done


for i in 1 2 3 4 5 6 7 8 9
do	
  sudo powertop --time=10 --csv=aleatoire_c_0$i.csv
  for j in 1 2 3 4 5
  do	
  	python3 sp.py -f result_py.bin graph/graph_0$i.bin	
	rm result_py.bin
  done
done



