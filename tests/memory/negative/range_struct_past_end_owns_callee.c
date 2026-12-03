// expect: error permission @ L26
// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X; question 497): &p[n] passed to a callee that owns *q: the call line carries TWO permission reports, the new row's (the pointer may point outside the structures this function holds) and the callee's own owns row's ("calls `own`, which needs to own `p[n]`, without owning it"); the harness compares category and line, so both rows are registered; before Part X the callee's row was the only report
// Pre-registered from record 0065 item 11 (Part X), before any run: two permission errors at the call (audit round X, probe d01: one before, two now). UNSURE: nothing but the order of the two messages, which the harness does not compare
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void own(struct P *q)
    CERASTES_REQUIRES(cerastes_owns(*q))
    CERASTES_ENSURES(cerastes_owns(*q))
{
  q->x = 1;
}

void pass_owned(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  own(&p[n]);  // <- here
}
