// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 6 (E7): the parameter reaches the quantified base of a nested `pure` application through a member (`total(s->v, 2)`), and the argument is an expression
// Pre-registered from record 0086 (S19 Part B), written after its code (test-mutator-4), before its first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int total(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(nonneg, a, n))
{
  return a[0] + 0 * n;
}

struct box {
  int v[4];
};

int g(const struct box *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->v[0] >= 0 && s->v[1] >= 0 && total(s->v, 2) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(*s) && r == 0)
{
  (void)s;
  return 0;
}

int element_call(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct box b[2] = {{{1, 2, 3, 4}}, {{5, 6, 7, 8}}};
  return g(b) + g(b + 1);
}
