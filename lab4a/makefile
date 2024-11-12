FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o
	gcc -o runprog.a main.o -lreadline $(FLAGS)
main.o: main.c
	gcc -c main.c $(FLAGS)

clean:
	rm *.o runprog.a
