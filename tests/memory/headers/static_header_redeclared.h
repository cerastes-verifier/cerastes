#include <cerastes.h>
#include <stddef.h>

typedef int cb_fn(int);
static int inc(int x);

cb_fn *get(void)
    CERASTES_ENSURES(r, r == inc);  // <- here
