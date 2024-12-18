#ifndef IO_STD_H
#define IO_STD_H
#include "defines.h"
#include <stdlib.h>

int read_zu_limited(size_t*, size_t, size_t);
int read_zu(size_t*);
status print_array(record *array, size_t len);
status scan_array(record **ptr, size_t *len);

#endif
