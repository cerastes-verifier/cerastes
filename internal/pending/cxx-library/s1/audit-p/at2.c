#include <stdlib.h>
#include <string.h>
#define G(f, T) _Generic(&f, T: 1UL, default: 0UL)
char (*fp)[1 + (G(malloc, void* (*)(unsigned long)) | G(free, void (*)(void*)) << 1 | G(memcpy, void* (*)(void*, const void*, unsigned long)) << 2 | G(strcpy, char* (*)(char*, const char*)) << 3 | G(memset, void* (*)(void*, int, unsigned long)) << 4 | G(strncpy, char* (*)(char*, const char*, unsigned long)) << 5 | G(calloc, void* (*)(unsigned long, unsigned long)) << 6 | G(labs, long (*)(long)) << 7 | G(abort, void (*)(void)) << 8 | G(exit, void (*)(int)) << 9 | G(strlen, unsigned long (*)(const char*)) << 10)] = 1;
