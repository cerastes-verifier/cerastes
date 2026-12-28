// expect: rejected cerastes-unsupported_annotation @ L40
// expect: rejected cerastes-unsupported_annotation @ L47
// expect: rejected cerastes-unsupported_annotation @ L59
// expect: rejected cerastes-unsupported_annotation @ L64
// expect: rejected cerastes-unsupported_annotation @ L74
// mode: c23, c++20
// twin: tests/memory/const_mem_forall.c
// Pins: an array member that is `const`, or behind a `const` member, stays refused as the argument of a quantifier or of a pure function (record 0082 item 6 beside record 0078 item 10), one form per function: a local's in a `check`, a member of a `const` member structure in a loop invariant, the same behind a pointer in a `check`, a global structure's in a contract, a pure function's argument
// Pre-registered at the join of S15's Part M with M4.5e3's session 4, before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

struct tags {
  const int a[4];
  int n;
};

struct box {
  const struct rec r;
  int n;
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

struct tags gt = {{1, 2, 3, 4}, 0};

int of_check(void)
{
  struct tags x = {{1, 2, 3, 4}, 0};
  CERASTES_CHECK(cerastes_forall(pos_at, x.a, 4));  // <- here
  return x.n;
}

int of_loop(void)
{
  struct box x = {{7, {1, 2, 3, 4}}, 0};
  CERASTES_INVARIANT(cerastes_forall(pos_at, x.r.m, 4))  // <- here
  CERASTES_DECREASES(3 - x.n)
  while (x.n < 3) {
    x.n = x.n + 1;
  }
  return x.n;
}

int of_pointer(struct box *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  CERASTES_CHECK(cerastes_forall(pos_at, p->r.m, 4));  // <- here
  return p->n;
}

int of_global(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(pos_at, gt.a, 4))  // <- here
    CERASTES_ENSURES(cerastes_reads(gt))
{
  return gt.n;
}

int of_app(struct tags *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  CERASTES_CHECK(first(p->a, 4) == p->a[0]);  // <- here
  return p->n;
}
