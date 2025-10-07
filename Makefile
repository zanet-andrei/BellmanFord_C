CC=gcc
CFLAGS=-Wall -Werror -g -std=gnu99
LIBS=-lcunit -lpthread
INCLUDE_HEADERS_DIRECTORY=-Iinclude
DOSSIER=graph/

sp: sp.c src/bellman_ford.c src/file_reading.c src/get.c  # add your other object files needed to compile your program here. !! The ordering is important !! if file_a.o depends on file_b.o, file_a.o must be placed BEFORE file_b.o in the list !
	$(CC) $(INCLUDE_HEADERS_DIRECTORY) $(CFLAGS) -o main $^ $(LIBS)    # this will run the following command: gcc -Wall -Werror -g -o sp sc.c other_object_filespresent_above.o ... -lcunit -lpthread


sp_mt: sp_mt.c src_mt/bellman_ford_mt.c src/file_reading.c src_mt/get_mt.c src/get.c   # add your other object files needed to compile your program here. !! The ordering is important !! if file_a.o depends on file_b.o, file_a.o must be placed BEFORE file_b.o in the list !
	$(CC) $(INCLUDE_HEADERS_DIRECTORY) $(CFLAGS) -o main_mt $^ $(LIBS)    # this will run the following command: gcc -Wall -Werror -g -o sp sc.c other_object_filespresent_above.o ... -lcunit -lpthread

%.o: %.c                  # if for example you want to compute example.c this will create an object file called example.o in the same directory as example.c. Don't forget to clean it in your "make clean"
	$(CC) $(INCLUDE_HEADERS_DIRECTORY) $(CFLAGS) -o $@ -c $<

run: 
	make clean 
	make sp
	./main -f result.bin $(input)
	make tests

mt_run: 
	make clean 
	make sp_mt
	./main_mt -f result.bin $(input)
	make mt_tests

print:
	make clean 
	make sp
	./main $(input)
	make tests

mt_print: 
	make clean 
	make sp_mt
	./main_mt $(input)
	make mt_tests

clean:
	rm -f src/*.o
	rm -f src/*.out
	rm -f *.out
	rm -f *.o
	rm -f result.*
	rm -f main
	rm -f main_mt
	# ...
	clear

tests:
	gcc -o test.out test.c -lcunit -std=c99
	./test.out	
	rm test.out

mt_tests:
	gcc -o test_mt.out test_mt.c -lcunit -std=c99
	./test_mt.out
	rm ./test_mt.out

# a .PHONY target forces make to execute the command even if the target already exists
.PHONY: clean tests
