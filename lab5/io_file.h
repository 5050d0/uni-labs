#ifndef IO_FILE_H
#define IO_FILE_H
#include "defines.h"
status scan_file_text(record **ptr, size_t* len, char* filename);
status write_file_text(record *ptr, size_t len, char* filename);
status scan_file_bin(record **ptr, size_t* len, char* filename);
status write_file_bin(record *ptr, size_t len, char* filename);


#endif
