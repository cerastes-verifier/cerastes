#include <cerastes.h>
#include <stddef.h>
typedef int cb_fn(int);
int inc(int x)
    CERASTES_REQUIRES(x < 100);
cb_fn *get(void)
    CERASTES_ENSURES(r, r == inc);
