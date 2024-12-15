#include "defines.h"
#include <stdlib.h>
#include <string.h>

int comp_SORT_QUICK_FIELD_MEANING_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_QUICK_FIELD_MEANING_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_QUICK_FIELD_WORD_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_QUICK_FIELD_WORD_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_QUICK_FIELD_STRESS_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_QUICK_FIELD_STRESS_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_BUBBLE_FIELD_MEANING_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_BUBBLE_FIELD_MEANING_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_BUBBLE_FIELD_WORD_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_BUBBLE_FIELD_WORD_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_BUBBLE_FIELD_STRESS_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_BUBBLE_FIELD_STRESS_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_HEAP_FIELD_MEANING_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_HEAP_FIELD_MEANING_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_HEAP_FIELD_WORD_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_HEAP_FIELD_WORD_DIRECTION_REVERSE(record *a, record *b);
int comp_SORT_HEAP_FIELD_STRESS_DIRECTION_NORMAL(record *a, record *b);
int comp_SORT_HEAP_FIELD_STRESS_DIRECTION_REVERSE(record *a, record *b);

void *get_comparator(sort_method method, sort_field field,
                     sort_direction direction) {
  switch (method) {
  case SORT_NONE:
    return NULL;
  case SORT_QUICK:
    switch (field) {
    case FIELD_MEANING:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_QUICK_FIELD_MEANING_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_QUICK_FIELD_MEANING_DIRECTION_REVERSE;
        break;
      }
      break;
    case FIELD_WORD:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_QUICK_FIELD_WORD_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_QUICK_FIELD_WORD_DIRECTION_REVERSE;
        break;
      }
      break;
    case FIELD_STRESS:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_QUICK_FIELD_STRESS_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_QUICK_FIELD_STRESS_DIRECTION_REVERSE;
        break;
      }
      break;
    }
    break;
  case SORT_BUBBLE:
    switch (field) {
    case FIELD_MEANING:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_BUBBLE_FIELD_MEANING_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_BUBBLE_FIELD_MEANING_DIRECTION_REVERSE;
        break;
      }
      break;
    case FIELD_WORD:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_BUBBLE_FIELD_WORD_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_BUBBLE_FIELD_WORD_DIRECTION_REVERSE;
        break;
      }
      break;
    case FIELD_STRESS:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_BUBBLE_FIELD_STRESS_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_BUBBLE_FIELD_STRESS_DIRECTION_REVERSE;
        break;
      }
      break;
    }
    break;
  case SORT_HEAP:
    switch (field) {
    case FIELD_MEANING:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_HEAP_FIELD_MEANING_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_HEAP_FIELD_MEANING_DIRECTION_REVERSE;
        break;
      }
      break;
    case FIELD_WORD:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_HEAP_FIELD_WORD_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_HEAP_FIELD_WORD_DIRECTION_REVERSE;
        break;
      }
      break;
    case FIELD_STRESS:
      switch (direction) {
      case DIRECTION_NORMAL:
        return &comp_SORT_HEAP_FIELD_STRESS_DIRECTION_NORMAL;
        break;
      case DIRECTION_REVERSE:
        return &comp_SORT_HEAP_FIELD_STRESS_DIRECTION_REVERSE;
        break;
      }
      break;
    }
    break;
  }
}
int comp_SORT_QUICK_FIELD_MEANING_DIRECTION_NORMAL(record *a,record* b){
return strcmp(a->meaning,b->meaning);
}
int comp_SORT_QUICK_FIELD_MEANING_DIRECTION_REVERSE(record *a,record* b){
return strcmp(b->meaning,a->meaning);
}
int comp_SORT_QUICK_FIELD_WORD_DIRECTION_NORMAL(record *a,record* b){
return strcmp(a->word,b->word);
}
int comp_SORT_QUICK_FIELD_WORD_DIRECTION_REVERSE(record *a,record* b){
return strcmp(b->word,a->word);
}
int comp_SORT_QUICK_FIELD_STRESS_DIRECTION_NORMAL(record *a,record* b){
return a->stress-b->stress;
}
int comp_SORT_QUICK_FIELD_STRESS_DIRECTION_REVERSE(record *a,record* b){
return b->stress-a->stress;
}
int comp_SORT_BUBBLE_FIELD_MEANING_DIRECTION_NORMAL(record *a,record* b){
return strcmp(a->meaning,b->meaning);
}
int comp_SORT_BUBBLE_FIELD_MEANING_DIRECTION_REVERSE(record *a,record* b){
return strcmp(b->meaning,a->meaning);
}
int comp_SORT_BUBBLE_FIELD_WORD_DIRECTION_NORMAL(record *a,record* b){
return strcmp(a->word,b->word);
}
int comp_SORT_BUBBLE_FIELD_WORD_DIRECTION_REVERSE(record *a,record* b){
return strcmp(b->word,a->word);
}
int comp_SORT_BUBBLE_FIELD_STRESS_DIRECTION_NORMAL(record *a,record* b){
return a->stress-b->stress;
}
int comp_SORT_BUBBLE_FIELD_STRESS_DIRECTION_REVERSE(record *a,record* b){
return b->stress-a->stress;
}
int comp_SORT_HEAP_FIELD_MEANING_DIRECTION_NORMAL(record *a,record* b){
return strcmp(a->meaning,b->meaning);
}
int comp_SORT_HEAP_FIELD_MEANING_DIRECTION_REVERSE(record *a,record* b){
return strcmp(b->meaning,a->meaning);
}
int comp_SORT_HEAP_FIELD_WORD_DIRECTION_NORMAL(record *a,record* b){
return strcmp(a->word,b->word);
}
int comp_SORT_HEAP_FIELD_WORD_DIRECTION_REVERSE(record *a,record* b){
return strcmp(b->word,a->word);
}
int comp_SORT_HEAP_FIELD_STRESS_DIRECTION_NORMAL(record *a,record* b){
return a->stress-b->stress;
}
int comp_SORT_HEAP_FIELD_STRESS_DIRECTION_REVERSE(record *a,record* b){
return b->stress-a->stress;
}
