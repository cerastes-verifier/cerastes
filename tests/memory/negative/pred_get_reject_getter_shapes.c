// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-pure_function @ L29
// expect: rejected cerastes-pure_function @ L35
// mode: c23, c++20
// twin: tests/memory/pred_get_basic.c
// Pins: 0069 item 8 (the getter's shape; home M4.5f2): a `requires` that mixes an atom with an instance, a body that is not exactly the one `return cerastes_unfolding(...);`, a body that reads without unfolding
// Pre-registered from record 0069 item 8, before any run; three refusals; the tags and the lines are question-160 candidates (UNSURE: `pure_function` at the function or the return)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PURE int mixed(struct cell *c, int *p)
    CERASTES_REQUIRES(cell(c) && cerastes_reads(*p))  // <- here
{
  return cerastes_unfolding(cell(c), c->x);
}

CERASTES_PURE int plus_one(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return cerastes_unfolding(cell(c), c->x) + 1;  // <- here2
}

CERASTES_PURE int no_unfolding(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  return c->x;  // <- here3
}
