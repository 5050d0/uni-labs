FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o readwline.o 
	gcc -o runprog.a *.o -lreadline $(FLAGS)
main.o: main.c
	gcc -c main.c $(FLAGS)
readwline.o: readwline.h readwline.c
	gcc -c readwline.c $(FLAGS)
	
clean:
	rm *.o runprog.a
