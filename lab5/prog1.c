#include "defines.h"
#include "io.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void free_all(record *array, size_t len, opts opts);
status check_opts(opts);
void print_help();
int main(int argc, char *argv[]) {

  opts opts;
  if (parse_options(argc, argv, &opts) != STATUS_OK) {
    return 1;
  }
  if (opts.help) {
    print_help();
    return 0;
  }
  if (check_opts(opts) != STATUS_OK) {
    return 1;
  }

  record *array;
  size_t len;
  if (read_record_array(opts.src, opts.src_file, &array, &len) != STATUS_OK) {
    fprintf(stderr, "Error reading!");
    return 1;
  }
  if (sort_array(array, len, opts.sort_method, opts.sort_direction,
                 opts.sort_field) != STATUS_OK) {
    fprintf(stderr, "Error sorting!");
    return 1;
  }
  if (write_record_array(opts.dst, opts.dst_file, array, len) != STATUS_OK) {
    fprintf(stderr, "Error writing!");
    return 1;
  }
  free_all(array, len, opts);
  return 0;
}
void print_help() {
  printf("Help:\n");
  printf("-i -- Input method\nPossible options: stdin, file_bin, file_text\n");
  printf(
      "-o -- Output method\nPossible options: stdout, file_bin, file_text\n");
  printf("-f -- Name of the input file\n");
  printf("-t -- Name of the output file\n");
  printf("-s -- Sort method\nPossible options: quick, bubble, heap.\nDoesn't "
         "sort if not specified.\n");
  printf("-d -- Sort field\nPossible options: word, meaning, stress\n");
  printf("-r -- reverse\nDoesn't reverse if not specified\n");
}
void free_all(record *array, size_t len, opts opts) {
  for (size_t i = 0; i < len; i++) {
    free(array[i].meaning);
    free(array[i].word);
  }
  free(array);
  free(opts.dst_file);
  free(opts.src_file);
}
status check_opts(opts opts) {
  if (opts.src == -1) {
    fprintf(stderr, "No input specified!\n");
    return STATUS_ERR;
  }
  if (opts.dst == -1) {
    fprintf(stderr, "No output specified!\n");
    return STATUS_ERR;
  }
  if ((opts.src == FROM_FILE_BIN || opts.src == FROM_FILE_TEXT) &&
      (opts.src_file == NULL)) {
    fprintf(stderr, "Input is from a file, yet no file is specified!\n");
    return STATUS_ERR;
  }
  if ((opts.dst == TO_FILE_BIN || opts.dst == TO_FILE_TEXT) &&
      (opts.dst_file == NULL)) {
    fprintf(stderr, "Output is to a file, yet no file is specified!\n");
    return STATUS_ERR;
  }
  if ((opts.sort_method != SORT_NONE) && (opts.sort_field == -1)) {
    fprintf(stderr,
            "Sort method is selected yet no sort field is specified!\n");
    return STATUS_ERR;
  }

  return 0;
}
