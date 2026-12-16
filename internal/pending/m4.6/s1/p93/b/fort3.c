#define _FORTIFY_SOURCE 2
#define __OPTIMIZE__ 1
#include <string.h>
int f(const char *s) { return (int)strlen(s); }
int g(char *d, const char *s) { strcpy(d, s); return 0; }
