FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o interactive_array.o array.o input.o
	gcc -o runprog.a main.o interactive_array.o array.o input.o $(FLAGS)
main.o: main.c input.h array.h interactive_array.h
	gcc -c main.c $(FLAGS)
interactive_array.o: interactive_array.c input.h array.h 
	gcc -c interactive_array.c $(FLAGS)
array.o: array.c input.h
	gcc -c array.c $(FLAGS)
input.o: input.c 
	gcc -c input.c $(FLAGS)

clean:
	rm  *.o runprog.a
