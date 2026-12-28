// today and after 4 (c): NULL exists for the front end only (the shim's own <stddef.h>); gcc and clang: not defined
#define _STRING_H
#include <string.h>
int main(void)
{
    int a[1] = {0};
#ifdef NULL
    return a[0];
#else
    return a[1];
#endif
}
