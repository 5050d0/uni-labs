#ifndef DEFINES_H
#define DEFINES_H
#include <stdio.h>
typedef enum status{
  STATUS_OK=0,
  STATUS_INVALID_OPT=1,
  STATUS_ERR=2,
} status;

typedef enum src {
  FROM_FILE_TEXT,
  FROM_FILE_BIN,
  FROM_STDIN,
} src;

typedef enum dst {
  TO_FILE_TEXT,
  TO_FILE_BIN,
  TO_STDOUT,
} dst;

typedef enum sort_method{
  SORT_NONE,
  SORT_QUICK,
  SORT_BUBBLE,
  SORT_HEAP,
} sort_method;

typedef enum sort_field{
  FIELD_WORD,
  FIELD_MEANING,
  FIELD_STRESS,
} sort_field;

typedef enum sort_direction{
  DIRECTION_NORMAL,
  DIRECTION_REVERSE,
} sort_direction;

typedef struct opts{
  src src;
  char* src_file;
  dst dst;
  char* dst_file;
  sort_method sort_method;
  sort_field sort_field;
  sort_direction sort_direction;
  unsigned long len;
  char help;
} opts;

typedef struct record{
  char* word;
  char* meaning;
  size_t stress;
} record;
#endif
