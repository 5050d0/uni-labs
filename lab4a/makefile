FLAGS = -Wpedantic -Wall -Wextra -g -O0

binary: main.o libreadwline.so 
	gcc -o runprog.a main.o -L. -lreadwline  $(FLAGS)
main.o: main.c
	gcc -c main.c $(FLAGS)

libreadwline.so: readwline.o
	gcc -shared -fPIC -o  libreadwline.so readwline.o
	
readwline.o: readwline.h readwline.c
	gcc -c -shared -fPIC readwline.c $(FLAGS)
	
clean:
	rm *.o runprog.a *.so
