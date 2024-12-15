FLAGS = -g -O0

runprog1.a: prog1.o io.o defines.h io_std.o io_file.o misc.o sort.o comparators.o
	gcc -o runprog1.a prog1.o io.o io_std.o io_file.o misc.o sort.o comparators.o -lreadline $(FLAGS)
prog1.o:prog1.c
	gcc -c prog1.c $(FLAGS)
io.o: io.c io.h
	gcc -c io.c $(FLAGS)
io_std.o: io_std.c io_std.h
	gcc -c io_std.c $(FLAGS)
io_file.o: io_file.c io_file.h
	gcc -c io_file.c $(FLAGS)
misc.o: misc.c misc.h
	gcc -c misc.c $(FLAGS)
sort.o: sort.c sort.h
	gcc -c sort.c $(FLAGS)
comparators.o: comparators.c comparators.h
	gcc -c comparators.c $(FLAGS)
clean:
	rm  *.o *.a
