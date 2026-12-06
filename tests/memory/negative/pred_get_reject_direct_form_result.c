// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and the Not built list (home M8, a new home beyond the plan's section 1): the direct form over the result (`cerastes_unfolding(cell(r), r->x)`)
// Pre-registered from record 0069 item 9 and edg-backend report 4, before any run; rejected: `unsupported_annotation` at the clause
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *make_cell(void)
    CERASTES_ENSURES(r, cell(r) && cerastes_unfolding(cell(r), r->x) == 0)  // <- here
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}
