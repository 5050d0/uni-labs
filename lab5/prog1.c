#include "defines.h"
#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
  opts opts;
  if (parse_options(argc, argv, &opts) != STATUS_OK) {
    return 1;
  }

  record *array;
  int len;
  if (read_record_array(opts.src, opts.src_file, &array, &len) != STATUS_OK)
    return 1;
  printf("%s\n", opts.src_file);
  if (write_record_array(opts.dst, opts.dst_file, array, len) != STATUS_OK)
    return 1;

  for (int i = 0; i < len; i++) {
    free(array[i].meaning);
    free(array[i].word);
  }
  free(array);
  free(opts.dst_file);
  free(opts.src_file);
  return 0;
}
