FLAGS = -g -O0

runprog1.a: prog1.o io.o defines.h input.o
	gcc -o runprog1.a prog1.o io.o input.o -lreadline $(FLAGS)
prog1.o:prog1.c
	gcc -c prog1.c $(FLAGS)
io.o: io.c io.h
	gcc -c io.c $(FLAGS)
input.o: input.c input.h
	gcc -c input.c $(FLAGS)
