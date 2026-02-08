#pragma once

#include <stdio.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "misc.h"
status get_key(char** ptr);

char get_yn();
status get_int(int* a);
status get_size_t(size_t* a);
status get_int_limited(int* a, int min, int max);
status get_size_t_limited(size_t* a, size_t min, size_t max);
