// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/memory/forall_struct_leaf_kinds.c
// Pins: 0082 item 2 (F1a) twin: the bool member of the second element is set while its v is below 0, so the quantified ensures fails
// Pre-registered from record 0082 item 2 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct Q {
  bool used;
  int v;
  int *link;
};

CERASTES_PURE bool used_ok(int i, const struct Q *q, int n)
{
  return !(0 <= i && i < n) || !q[i].used || q[i].v >= 0;
}

void reset(struct Q *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && cerastes_forall(used_ok, q, n))
{
  (void)n;
  q[0].used = true;
  q[0].v = 1;
  q[0].link = NULL;
  q[1].used = true;
  q[1].v = -5;
  q[1].link = NULL;
} // <- here
