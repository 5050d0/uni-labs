#pragma once

#include <dirent.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#include "misc.h"
#include "stack.h"

typedef struct Item {
  DIR *dir;
  char path[PATH_MAX];
} Item;

status cat_move(Stack *, DIR **);
status cat_print(DIR *);
status cat_back(Stack *, DIR **);
void free_item(Item *);
