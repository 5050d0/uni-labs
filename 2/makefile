FLAGS = -Wpedantic -Wall -Wextra
# BUILD=RELEASE/DEBUG
# LIB=DYNAMIC/STATIC
# STACK=VEC/LIST
ifeq ($(BUILD),RELEASE))
	echo Build type - release
	FLAGS += -O3
else
	echo Build type - debug
	FLAGS+= -O0 -g
endif

ifeq ($(STACK),VEC))
	echo Stack type - vec
	STACK_IMPL = stack_vec.c
else
	echo Stack type - list
	STACK_IMPL = stack_list.c
endif


binary: main.o interactive_array.o array.o input.o
	gcc -o runprog.a main.o interactive_array.o array.o input.o $(FLAGS)
main.o: main.c input.h array.h interactive_array.h
	gcc -c main.c $(FLAGS)

clean:
	rm  *.o *.a *.so
