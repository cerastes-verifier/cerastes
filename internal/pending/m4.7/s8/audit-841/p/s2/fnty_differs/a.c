#include <cerastes.h>
typedef int cb_fn(int x)
    CERASTES_ENSURES(r, r == 1);
#include "h.h"
int run(cb_fn *f) { return f(0); }
