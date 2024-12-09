FLAGS = -g -O0

runprog1.a: prog1.o io.o defines.h io_std.o
	gcc -o runprog1.a prog1.o io.o io_std.o -lreadline $(FLAGS)
prog1.o:prog1.c
	gcc -c prog1.c $(FLAGS)
io.o: io.c io.h
	gcc -c io.c $(FLAGS)
io_std.o: io_std.c io_std.h
	gcc -c io_std.c $(FLAGS)
