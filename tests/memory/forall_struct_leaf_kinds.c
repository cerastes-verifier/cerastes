// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1a): a bool leaf and a pointer leaf under the binder: a callee that establishes a clause with a guard that reads the bool member, and one that uses it through one member; an enumeration leaf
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

enum kind {
  EMPTY,
  FULL,
};

struct C {
  enum kind k;
  int v;
};

CERASTES_PURE bool all_full(int i, const struct C *p, int n)
{
  return !(0 <= i && i < n) || p[i].k == FULL;
}

int first_kind(const struct C *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(all_full, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[0].k == FULL;
}

int caller_kinds(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct C v[2] = {{FULL, 0}, {FULL, 1}};
  return first_kind(v, 2);
}
