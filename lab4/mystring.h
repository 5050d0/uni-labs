#ifndef my_string_h
#define my_string_h

#include <stdlib.h>

void *memcpy(void* dest, const void* src, size_t n);
wchar_t* mywcstok(wchar_t* wcs, const wchar_t* delim, wchar_t **ptr);

#endif
