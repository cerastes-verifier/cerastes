namespace A { int inc(int x) { return x > 0 ? 1 : 0; } }
using A::inc;
#include "h.h"
cb_fn *pick(void) { return inc; }
