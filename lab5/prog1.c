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

  printf("word:%s\ndesc:%s\nstress:%d\nlen:%d\n", array[0].word,
         array[0].meaning, array[0].stress, len);

  if (write_record_array(opts.dst, opts.dst_file, array, len) != STATUS_OK)
    return 1;

  for (int i = 0; i < len; i++) {
    free(array[i].meaning);
    free(array[i].word);
  }
  free(array);
  return 0;
}
