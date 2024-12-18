FLAGS = -g -O3 -Wall -Wpedantic

runprog1.a: prog1.o io.o defines.h io_std.o io_file.o misc.o sort.o comparators.o sort_impl.o myreadline.o 
	gcc -o runprog1.a prog1.o io.o io_std.o io_file.o misc.o sort.o comparators.o sort_impl.o myreadline.o  -lreadline $(FLAGS)
runprog2.a: prog2.o io.o defines.h io_std.o io_file.o misc.o sort.o comparators.o sort_impl.o myreadline.o 
	gcc -o runprog2.a prog2.o io.o io_std.o io_file.o misc.o sort.o comparators.o sort_impl.o myreadline.o  -lreadline $(FLAGS)
prog1.o:prog1.c
	gcc -c prog1.c $(FLAGS)
prog2.o:prog2.c
	gcc -c prog2.c $(FLAGS)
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
sort_impl.o: sort_impl.c sort_impl.h
	gcc -c sort_impl.c $(FLAGS)
myreadline.o: myreadline.c myreadline.h
	gcc -c myreadline.c $(FLAGS)
clean:
	rm  *.o *.a
