// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1a): a bool leaf and a pointer leaf under the binder: a callee that establishes a clause with a guard that reads the bool member, and one that uses it through one member
// Pre-registered from record 0082 item 2 (F1a), before the code: verifies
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

CERASTES_PURE bool no_link(int i, const struct Q *q, int n)
{
  return !(0 <= i && i < n) || q[i].link == NULL;
}

void reset(struct Q *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && cerastes_forall(used_ok, q, n) && cerastes_forall(no_link, q, n))
{
  (void)n;
  q[0].used = true;
  q[0].v = 1;
  q[0].link = NULL;
  q[1].used = false;
  q[1].v = -5;
  q[1].link = NULL;
}

int first_v(const struct Q *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(q, n) && 0 < n && cerastes_forall(used_ok, q, n) && q[0].used)
    CERASTES_ENSURES(r, cerastes_reads_range(q, n) && 0 <= r)
{
  (void)n;
  return q[0].v;
}
