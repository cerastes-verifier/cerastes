#include <cerastes.h>
#include <stddef.h>
enum { M = N };
int get(void)
    CERASTES_ENSURES(r, r == M);
