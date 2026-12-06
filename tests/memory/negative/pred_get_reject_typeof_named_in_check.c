// expect: rejected cerastes-spec_call_in_code @ L28
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 11 (audit B, S1): a local whose type is `__typeof__(cell_value(c))` that a `CERASTES_CHECK` names is a use of a specification function in code: the excusal of C1 covers only a type named by a node under a cerastes attribute's argument, and a local named in a `check` is not that (the check's own expression names the local, not the type)
// Pre-registered from record 0069 item 11 and audit B (probe c1a), before any run; rejected: `spec_call_in_code` at the declaration (the edg-backend narrows C1 for this; until then the audit's run verified it, so this twin is red before that fix lands)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int cell_value(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x);
}

int in_code(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(r, cell(c))
{
  __typeof__(cell_value(c)) v = 0;  // <- here
  CERASTES_CHECK(v == 0);
  return v;
}
