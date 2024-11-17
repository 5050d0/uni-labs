FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o libreadwline.a 
	gcc -o runprog.a main.o -L. -lreadwline  $(FLAGS)
main.o: main.c
	gcc -c main.c $(FLAGS)

libreadwline.a: readwline.o
	ar rcs libreadwline.a readwline.o
	
readwline.o: readwline.h readwline.c
	gcc -c -shared -fPIC readwline.c $(FLAGS)
	
libs: libreadwline.a

clean:
	rm *.o runprog.a *.so
