#include <string.h>
int f(char *d, const char *s, unsigned long n)
{
    memcpy(d, s, n);
    return (int)strlen(s) + strcmp(s, d) + memcmp(s, d, n) + (memset(d, 0, n) == d) + (strcpy(d, s) == d);
}
