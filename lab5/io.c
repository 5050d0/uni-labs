#include "io.h"
#include "defines.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <readline/readline.h>
status parse_options(int argc, char *argv[], opts *r) {
  opts result = {-1, NULL, -1, NULL, SORT_NONE, -1, DIRECTION_NORMAL};
  int c;
  while ((c = getopt(argc, argv, "i:o:f:t:s:rd:")) != -1) {
    switch (c) {
    case 'i':
      if (strcmp(optarg, "stdin") == 0)
        result.src = FROM_STDIN;
      else if (strcmp(optarg, "file_text") == 0)
        result.src = FROM_FILE_TEXT;
      else if (strcmp(optarg, "file_bin") == 0)
        result.src = FROM_FILE_BIN;
      else {
        fprintf(stderr, "Invalid input option!");
        return STATUS_INVALID_OPT;
      }
      break;
    case 'o':
      if (strcmp(optarg, "stdout") == 0)
        result.dst = TO_STDOUT;
      else if (strcmp(optarg, "file_text") == 0)
        result.dst = TO_FILE_TEXT;
      else if (strcmp(optarg, "file_bin") == 0)
        result.dst = TO_FILE_BIN;
      else {
        fprintf(stderr, "Invalid output option!");
        return STATUS_INVALID_OPT;
      }
      break;
    case 'f':
      if (strlen(optarg) > 0)
        result.src_file = strdup(optarg);
      else {
        fprintf(stderr, "Invalid input file option!");
        return STATUS_INVALID_OPT;
      }
      break;
    case 't':
      if (strlen(optarg) > 0)
        result.dst_file = strdup(optarg);
      else {
        fprintf(stderr, "Invalid output file option!");
        return STATUS_INVALID_OPT;
      }
      break;
    case 's':
      if (strcmp(optarg, "quick") == 0)
        result.sort_method = SORT_QUICK;
      else if (strcmp(optarg, "bubble") == 0)
        result.sort_method = SORT_BUBBLE;
      else if (strcmp(optarg, "heap") == 0)
        result.sort_method = SORT_HEAP;
      else {
        fprintf(stderr, "Invalid sort method!");
        return STATUS_INVALID_OPT;
      }
      break;
    case 'r':
      result.sort_direction = DIRECTION_REVERSE;
      break;
    case 'd':
      if (strcmp(optarg, "word") == 0)
        result.sort_field = FIELD_WORD;
      else if (strcmp(optarg, "meaning") == 0)
        result.sort_field = FIELD_MEANING;
      else if (strcmp(optarg, "stress") == 0)
        result.sort_field = FIELD_STRESS;
      else {
        fprintf(stderr, "Invalid sort field!");
        return STATUS_INVALID_OPT;
      }
      break;
    case '?':
      fprintf(stderr, "Invalid option!");
      return STATUS_INVALID_OPT;
      break;
    default:
      return STATUS_INVALID_OPT;
      break;
    }
  }

  *r = result;
  return STATUS_OK;
}
status read_record_array(src source, char *filename, record **ptr, int *len) {
  int n;
  switch (source) {
  case FROM_STDIN:
    printf("Enter the number of elements:");
    if (read_int_limited(&n, 0, 999999999) != 0)
      return STATUS_ERR;
    record *array = malloc(sizeof(record) * n);
    *len = n;
    for (int i = 0; i < n; i++) {
      record temp;
      char *word = NULL;
      char *meaning = NULL;
      int stress = -1;
      int flag = 0;
      do {
        word = readline("Enter the word:");
        if (word == NULL)
          flag = 1;
        else {
          if (strlen(word) > 20) {
            printf("Word must be shorter than 20 letters");
            free(word);
            flag = 1;
          } else {
            flag = 0;
          }
        }
      } while (flag);
      flag = 0;
      do {
        meaning = readline("Enter the word:");
        if (meaning == NULL)
          flag = 1;
        else
          flag = 0;
      } while (flag);

      printf("Enter the number of the stressed letter:");
      if (read_int(&stress) != 0)
        return STATUS_ERR;
      temp.stress = stress;
      temp.meaning = meaning;
      temp.word = word;
      array[i] = temp;
    }
    *ptr = array;

    break;
  case FROM_FILE_TEXT:
    break;
  case FROM_FILE_BIN:
    break;
  }
  return STATUS_OK;
}
