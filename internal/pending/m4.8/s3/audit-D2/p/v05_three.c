#include <cerastes.h>
#include <stdlib.h>
struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c) { return cerastes_owns_block(c); }
CERASTES_PURE int val(struct cell *c) CERASTES_REQUIRES(cell(c)) { return cerastes_unfolding(cell(c), c->x); }
void a(struct cell *c) CERASTES_REQUIRES(val(c) == 1 && cell(c)) CERASTES_ENSURES(cell(c)) { }
