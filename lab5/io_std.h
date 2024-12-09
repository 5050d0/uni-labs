#ifndef IO_STD_H
#define IO_STD_H
#include "defines.h"

int read_int_limited(int*, int, int);
int read_int(int*);
status print_array(record *array, int len);
status scan_array(record **ptr, int *len);

#endif
