#ifndef IO_H
#define IO_H
#include "defines.h"
#include <stdio.h>
status parse_options(int, char*[], opts*);

status read_record_array(src,char*,record**,size_t*);
status write_record_array(dst,char*,record*,size_t);


#endif
