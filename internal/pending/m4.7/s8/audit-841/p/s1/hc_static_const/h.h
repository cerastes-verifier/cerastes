#include <cerastes.h>
#include <stddef.h>
static const int M = N;
int get(void)
    CERASTES_ENSURES(r, r == M);
