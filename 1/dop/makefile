FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o irrmat.o input.o
	gcc -o runprog.a main.o irrmat.o input.o -lreadline $(FLAGS)
main.o: main.c input.h misc.h irrmat.h
	gcc -c main.c $(FLAGS)
irrmat.o: irrmat.c irrmat.h
	gcc -c irrmat.c $(FLAGS)
input.o: input.c input.h
	gcc -c input.c $(FLAGS)

clean:
	rm  *.o runprog.a
