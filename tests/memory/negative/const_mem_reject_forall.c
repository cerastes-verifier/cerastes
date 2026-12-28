// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_array.c
// Pins: `p->a` with `const int a[4]` as a quantifier's argument stays refused (record 0082 item 6; asked by the M4.5e3 session)
// Pre-registered from record 0078 item 10 (Part M), before any run: UNSURE: the tag (the row may be `forall_argument_mismatch`)
#include <cerastes.h>
#include <stddef.h>

struct s {
  const int a[4];
};

CERASTES_PURE bool nonneg(int i, const int *q, int n)
{
  return !(0 <= i && i < n) || q[i] >= 0;
}

int f(const struct s *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(nonneg, p->a, 4))  // <- here
    CERASTES_ENSURES(cerastes_reads(*p))
{
  return p->a[0];
}
