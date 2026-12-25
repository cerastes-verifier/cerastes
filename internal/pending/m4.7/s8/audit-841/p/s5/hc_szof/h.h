#include <cerastes.h>
#include <stddef.h>
static const int M = sizeof(buf);
int get(void)
    CERASTES_ENSURES(r, r == M);
