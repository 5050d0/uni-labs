#include "defines.h"
#include <stdlib.h>
#include <string.h>
int comp_FIELD_MEANING_DIRECTION_NORMAL(record *a, record *b);
int comp_FIELD_MEANING_DIRECTION_REVERSE(record *a, record *b);
int comp_FIELD_WORD_DIRECTION_NORMAL(record *a, record *b);
int comp_FIELD_WORD_DIRECTION_REVERSE(record *a, record *b);
int comp_FIELD_STRESS_DIRECTION_NORMAL(record *a, record *b);
int comp_FIELD_STRESS_DIRECTION_REVERSE(record *a, record *b);

void *get_comparator(sort_field field, sort_direction direction) {
  switch (field) {
  case FIELD_MEANING:
    if (direction == DIRECTION_NORMAL)
      return &comp_FIELD_MEANING_DIRECTION_NORMAL;
    else
      return &comp_FIELD_MEANING_DIRECTION_REVERSE;
    break;
  case FIELD_WORD:
    if (direction == DIRECTION_NORMAL)
      return &comp_FIELD_WORD_DIRECTION_NORMAL;
    else
      return &comp_FIELD_WORD_DIRECTION_REVERSE;
    break;
  case FIELD_STRESS:
    if (direction == DIRECTION_NORMAL)
      return &comp_FIELD_STRESS_DIRECTION_NORMAL;
    else
      return &comp_FIELD_STRESS_DIRECTION_REVERSE;
    break;
  }
}
int comp_FIELD_MEANING_DIRECTION_NORMAL(record *a, record *b) {
  return strcmp(a->meaning, b->meaning);
}
int comp_FIELD_MEANING_DIRECTION_REVERSE(record *a, record *b) {
  return strcmp(b->meaning, a->meaning);
}
int comp_FIELD_WORD_DIRECTION_NORMAL(record *a, record *b) {
  return strcmp(a->word, b->word);
}
int comp_FIELD_WORD_DIRECTION_REVERSE(record *a, record *b) {
  return strcmp(b->word, a->word);
}
int comp_FIELD_STRESS_DIRECTION_NORMAL(record *a, record *b) {
  return a->stress - b->stress;
}
int comp_FIELD_STRESS_DIRECTION_REVERSE(record *a, record *b) {
  return b->stress - a->stress;
}
