#ifndef IO_H
#define IO_H
#include "defines.h"

status parse_options(int, char*[], opts*);

status read_record_array(src,char*,record**,int*);
status write_record_array(dst,char*,record*,int);


#endif
