#include "h.h"
static void set_it(struct s *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->cb == inc)
{ p->cb = inc; }
setter_fn *get_setter(void) { return set_it; }
