#include "h.h"
static int inc(int x) { return x > 0 ? 1 : 0; }
cb_fn *get(void) { return inc; }
