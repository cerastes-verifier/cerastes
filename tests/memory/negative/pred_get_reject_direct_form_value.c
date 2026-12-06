// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L36
// expect: rejected cerastes-unsupported_annotation @ L42
// expect: rejected cerastes-unsupported_annotation @ L49
// mode: c23, c++20
// twin: tests/memory/pred_get_direct_form.c
// Pins: 0069 item 9 and the Not built list (home M8, a new home beyond the plan's section 1): the direct form's value holds a call (`five()`), a variable (a global), a pointer parameter other than its instance's, or names the result
// Pre-registered from record 0069 item 9 and edg-backend report 4, before any run; four refusals at the clause (the tag is the encoder's; the first run may show a different line for the global, whose own rule is decision 0041 item 12)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int five(void)
{
  return 5;
}

int g_val;

void v_call(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x + five()) == 0)  // <- here
{
}

void v_global(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x + g_val) == 0)  // <- here2
{
}

void v_other(struct cell *c, struct cell *d)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c) && cerastes_unfolding(cell(c), c->x + d->x) == 0)  // <- here3
{
  (void)d;
}

int v_result(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c) && cerastes_unfolding(cell(c), c->x + r) == 0)  // <- here4
{
  return 0;
}
