#include "io.h"
#include "defines.h"
#include "io_file.h"
#include "io_std.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

status parse_options(int argc, char *argv[], opts *r) {
  opts result = {-1, NULL, -1, NULL, SORT_NONE, -1, DIRECTION_NORMAL, 0, 0};
  int c;
  while ((c = getopt(argc, argv, "hi:o:f:t:s:rd:n:")) != -1) {
    switch (c) {
    case 'h':
      result.help = 1;
      break;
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
    case 'n':
      if (strlen(optarg) > 0)
        result.len = strtoul(optarg, NULL, 10);
      else {
        fprintf(stderr, "Invalid len!!");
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
status read_record_array(src source, char *filename, record **ptr,
                         size_t *len) {
  switch (source) {
  case FROM_STDIN:
    if (scan_array(ptr, len) != STATUS_OK)
      return STATUS_ERR;
    break;
  case FROM_FILE_TEXT:
    if (scan_file_text(ptr, len, filename) != STATUS_OK)
      return STATUS_ERR;
    break;
  case FROM_FILE_BIN:
    if (scan_file_bin(ptr, len, filename) != STATUS_OK)
      return STATUS_ERR;
    break;
  }
  return STATUS_OK;
}

status write_record_array(dst destination, char *filename, record *array,
                          size_t len) {
  switch (destination) {
  case TO_STDOUT:
    print_array(array, len);
    break;
  case TO_FILE_BIN:
    if (write_file_bin(array, len, filename) != STATUS_OK)
      return STATUS_ERR;
    break;
  case TO_FILE_TEXT:
    if (write_file_text(array, len, filename) != STATUS_OK)
      return STATUS_ERR;
    break;
  }
  return STATUS_OK;
}
