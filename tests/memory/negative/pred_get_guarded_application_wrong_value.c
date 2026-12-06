// expect: error permission @ L29
// expect: error postcondition @ L29
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (a guarded application whose value row can fail; `viper_mutate.py`'s twin for the group of `pred_get_false_alarm_guarded_application.c`): with one instance, `c2` may equal `c1`: on that path the framing row passes, the guard is true and the clause `c1 != c2 || cell_value(c2) == 8` is about an unknown value, so the value row fails; on the other path the framing row fails (the listed false alarm). Two instances would make `c1 != c2` known (two full liveness cells), the clause trivially true and the row unfailable
// Pre-registered from record 0069 item 8, before any run; first registered with two instances (it VERIFIED: the distinct instances make `c1 != c2` true; not a soundness finding); corrected (question 160, first run): one instance, two errors at the closing brace: `permission` (the path where c2 is another object) and `postcondition` (the path c2 == c1)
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

void guarded_wrong(struct cell *c1, struct cell *c2)
    CERASTES_REQUIRES(cell(c1))
    CERASTES_ENSURES(cell(c1) && (c1 != c2 || cell_value(c2) == 8))
{
}  // <- here
