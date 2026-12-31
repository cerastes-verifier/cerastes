#include <cerastes.h>
struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c) { return cerastes_owns_block(c); }
void look(struct cell *c) CERASTES_REQUIRES(cerastes_live(c)) { }
void touch(struct cell *c) CERASTES_REQUIRES(cell(c)) CERASTES_ENSURES(cell(c)) { CERASTES_UNFOLD(cell(c)); c->x = 1; CERASTES_FOLD(cell(c)); }
void a_live_folded(struct cell *a) CERASTES_REQUIRES(cell(a)) CERASTES_ENSURES(cell(a))
{ look(a); }
void b_loop_outside(struct cell *a) CERASTES_REQUIRES(cell(a)) CERASTES_ENSURES(cell(a))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) { touch(a); i = i + 1; }
}
