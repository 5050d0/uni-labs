#ifndef my_string_h
#define my_string_h

#include <stdlib.h>

void *mywmemcpy(wchar_t* dest, const wchar_t* src, size_t n);
wchar_t* mywcstok(wchar_t* wcs, const wchar_t* delim, wchar_t **ptr);
size_t mywcslen(const wchar_t*);
wchar_t* mywcsdup(const wchar_t*);

#endif
