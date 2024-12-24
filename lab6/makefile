FLAGS = -O0 -g

prog: main.o liststring.o
	gcc main.o liststring.o -o runprog.a $(FLAGS)


main.o: main.c
	gcc -c main.c $(FLAGS)
liststring.o: liststring.c liststring.h
	gcc -c liststring.c $(FLAGS)
