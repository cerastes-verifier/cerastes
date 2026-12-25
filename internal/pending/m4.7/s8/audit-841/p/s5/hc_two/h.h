#include <cerastes.h>
#include <stddef.h>
enum { M = N };
static const int L = M + 1;
int get(void)
    CERASTES_ENSURES(r, r == L);
