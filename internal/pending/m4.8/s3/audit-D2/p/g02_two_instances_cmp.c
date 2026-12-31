#include <cerastes.h>
#include <stdlib.h>
struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c) { return cerastes_owns_block(c); }
void f(struct cell *a, struct cell *b) CERASTES_REQUIRES(cell(a) && cell(b)) CERASTES_ENSURES(cell(a) && cell(b))
{ CERASTES_CHECK(a != b); }
