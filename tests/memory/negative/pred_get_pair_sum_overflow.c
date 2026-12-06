// expect: error overflow @ L28
// mode: c23, c++20
// twin: tests/memory/pred_get_pair_sum.c
// Pins: 0069 item 8 (the getter's definition check): with `int` members the `E` `p->a + p->b` may overflow, reported in the getter at the operation
// Pre-registered from record 0069 item 8, before any run; one error: `overflow` at the `+` in the getter (its `__wf` method assumes only the members' type ranges)
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int a;
  int b;
};

CERASTES_PREDICATE bool pair(struct pair *p)
{
  return cerastes_owns_block(p);
}

CERASTES_PURE int pair_a(struct pair *p)
    CERASTES_REQUIRES(pair(p))
{
  return cerastes_unfolding(pair(p), p->a);
}

CERASTES_PURE int pair_sum(struct pair *p)
    CERASTES_REQUIRES(pair(p))
{
  return cerastes_unfolding(pair(p), p->a + p->b);  // <- here
}

int main(void)
{
  return 0;
}
