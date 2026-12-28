// main today (the pinned vlibc): the shim's guard cuts the platform's <stdlib.h> off; part P's (b) closes it
#define VLIBC_STDLIB_H
#include <stdlib.h>
int main(void)
{
    int a[1] = {0};
#ifdef EXIT_FAILURE
    return a[1];
#else
    return a[0];
#endif
}
