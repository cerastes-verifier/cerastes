#define _FORTIFY_SOURCE 2
#define __OPTIMIZE__ 1
#include <string.h>
int f(char *d, const char *s, unsigned long n) { memcpy(d, s, n); return 0; }
