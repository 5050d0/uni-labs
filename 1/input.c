#include "misc.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
status get_int(int *n) {
  long val;
  char *line = NULL;
  size_t len = 0;
  char *endptr = NULL;
  ssize_t read;
  char success = 0;
  char *old;
  while (success != 1) {
    read = getline(&line, &len, stdin);
    old = line;

    if (read != -1) {
      line = strtok(line, " \t");
      val = strtol(line, &endptr, 10);
      len = len + line - old;
      if ((errno == ERANGE) || (val < INT_MIN) || (val > INT_MAX)) {
        printf("Число вне допустимых значений!\n");
        free(old);
        errno = 0;
      } else if ((endptr == line) || (*endptr != '\n' && *endptr != '\0') ||
                 ((endptr - len) != line)) {
        printf("Надо ввести целое число!\n");
        free(old);
      } else {
        success = 1;
      }
    } else {
      free(old);
      return ERR;
    }
  }

  *n = (int)val;
  free(old);
  return OK;
}
status get_size_t(size_t *n) {
  unsigned long long val;
  char *line = NULL;
  size_t len = 0;
  char *endptr = NULL;
  ssize_t read;
  char success = 0;
  char *old;
  while (success != 1) {
    read = getline(&line, &len, stdin);
    old = line;
    line = strtok(line, " \t");
    if (read != -1) {
      val = strtoul(line, &endptr, 10);
      if ((errno == ERANGE) || (line[0] == '-')) {
        printf("Число вне допустимых значений!\n");
        errno = 0;
        free(old);
      } else if ((endptr == line) || (*endptr != '\n' && *endptr != '\0')) {
        printf("Надо ввести целое число!\n");
        free(old);
      } else {
        success = 1;
      }
    } else {
      free(old);
      return ERR;
    }
  }

  *n = val;
  free(old);
  return OK;
}
status get_int_limited(int *a, int min, int max) {
  char run = 1;
  status stat;
  while (run) {
    stat = get_int(a);
    if (stat == OK) {
      if (!(*a <= max && *a >= min)) {
        printf("Число должно быть не меньше %d и не больше %d!\n", min, max);
      } else {
        run = 0;
      }
    } else {
      run = 0;
    }
  }

  return stat;
}
status get_size_t_limited(size_t *a, size_t min, size_t max) {

  char run = 1;
  status stat;
  while (run) {
    stat = get_size_t(a);
    if (stat == OK) {
      if (!(*a <= max && *a >= min)) {
        printf("Число должно быть не меньше %lu и не больше %lu!\n", min, max);
      } else {
        run = 0;
      }
    } else {
      run = 0;
    }
  }

  return stat;
}
