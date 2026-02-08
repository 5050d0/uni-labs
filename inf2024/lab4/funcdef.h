#include <wchar.h>
#ifndef anywcslen

#ifdef my_funcs
#define anywcslen mywcslen
#define anywcsdup mywcsdup
#define anywcstok mywcstok
#define anywmemcpy mywmemcpy
#else
#define anywcslen wcslen
#define anywcsdup wcsdup
#define anywcstok wcstok
#define anywmemcpy wmemcpy
#endif

#endif
