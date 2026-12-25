#include <cerastes.h>
#include <stddef.h>
typedef int cb_fn(int);
cb_fn *pick(void)
    CERASTES_ENSURES(r, r == inc);
