#include "defines.h"
#include "io.h"
#include "sort.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
status check_opts(opts);
void sfree(record *array, size_t len);
#define TIMES 10
status gen_array(size_t, record **, size_t *);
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

  clock_t alltime = 0;
  clock_t timer;
  record *array;
  size_t len;
  for (size_t j = 0; j < TIMES; j++) {
    if (gen_array(opts.len, &array, &len) != STATUS_OK) {
      fprintf(stderr, "Error reading!");
      return 1;
    }
    timer = clock();
    if (sort_array(array, len, opts.sort_method, opts.sort_direction,
                   opts.sort_field) != STATUS_OK) {
      fprintf(stderr, "Error sorting!");
      return 1;
    }
    alltime += clock() - timer;
    // write_record_array(TO_FILE_TEXT, "outfile", array, len);
    sfree(array, len);
  }
  printf("%lf", (double)(alltime) / CLOCKS_PER_SEC);
  free(opts.dst_file);
  free(opts.src_file);
  return 0;
}
void print_help() {
  printf("Help:\n");
  printf("-n -- Length of randomly generated array\n");
  printf("-s -- Sort method\nPossible options: quick, bubble, heap.\nDoesn't "
         "sort if not specified.\n");
  printf("-d -- Sort field\nPossible options: word, meaning, stress\n");
  printf("-r -- reverse\nDoesn't reverse if not specified\n");
}
void sfree(record *array, size_t len) {
  for (size_t i = 0; i < len; i++) {
    free(array[i].meaning);
    free(array[i].word);
  }
  free(array);
}
status check_opts(opts opts) {
  if ((opts.sort_method != SORT_NONE) && (opts.sort_field == -1)) {
    fprintf(stderr,
            "Sort method is selected yet no sort field is specified!\n");
    return STATUS_ERR;
  }
  if (opts.len == 0) {
    fprintf(stderr, "NO LEN!");
    return STATUS_ERR;
  }

  return 0;
}
status gen_array(size_t targetlen, record **ptr, size_t *len) {
  record *array = malloc(sizeof(record) * targetlen);
  if (array == NULL)
    return STATUS_ERR;
  record currarray;

  for (size_t i = 0; i < targetlen; i++) {

    size_t wordlen = rand() % 100 + 5;
    size_t meaninglen = rand() % 100 + 5;
    char *word = malloc(wordlen);
    char *meaning = malloc(meaninglen);
    for (size_t j = 0; j < wordlen - 1; j++) {
      word[j] = '0' + rand() % 72;
    }

    word[wordlen - 1] = '\0';
    for (size_t j = 0; j < meaninglen - 1; j++) {
      meaning[j] = '0' + rand() % 72;
    }
    meaning[meaninglen - 1] = '\0';

    currarray.word = word;
    currarray.meaning = meaning;
    currarray.stress = 1 + rand() % wordlen;

    array[i] = currarray;
  }
  *len = targetlen;
  *ptr = array;
  return STATUS_OK;
}
