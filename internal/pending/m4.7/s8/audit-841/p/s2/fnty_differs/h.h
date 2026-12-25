#include <cerastes.h>
#include <stddef.h>
int run(cb_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 1);
