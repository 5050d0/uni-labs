
#ifndef COMPARATORS_H
#define COMPARATORS_H
#include "defines.h"
typedef int (*comparator_fn)(const record *, const record *);
comparator_fn get_comparator(sort_field field, sort_direction direction);
#endif
