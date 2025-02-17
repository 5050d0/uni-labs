FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o irrmat.o
	gcc -o runprog.a main.o irrmat.o -lreadline $(FLAGS)
main.o: main.c misc.h irrmat.h
	gcc -c main.c $(FLAGS)
irrmat.o: irrmat.c irrmat.h
	gcc -c irrmat.c $(FLAGS)

clean:
	rm  *.o runprog.a
