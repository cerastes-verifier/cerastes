#include "h.h"
struct C { static int *f() CERASTES_ENSURES(r, r == &slot); int pad; };
int *C::f() { return &slot; }
