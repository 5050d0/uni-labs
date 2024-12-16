#include "comparators.h"
#include "defines.h"
#include "sort_impl.h"
#include <stdio.h>
#include <stdlib.h>

int compar(record a, record b);

status sort_array(record *array, size_t len, sort_method method,
                  sort_direction direction, sort_field field) {

  if (method == SORT_NONE)
    return STATUS_OK;
  void *cmp = get_comparator(field, direction);
  switch (method) {
  case SORT_QUICK:
    printf("\nsqsort\n");
    qsort(array, len, sizeof(record), cmp);
    break;
  case SORT_HEAP:
    heapsort(array, len, sizeof(record), cmp);
    break;
  case SORT_BUBBLE:
    bubblesort(array, len, sizeof(record), cmp);
    break;
  case SORT_NONE:
    break;
  }
  return STATUS_OK;
}
