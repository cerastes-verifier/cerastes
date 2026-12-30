// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a quantified `ensures` under `reads(*p)` may use what the quantified `requires` says of the same elements: the
// positive side of the false alarm negative/forall_element_fact_ensures_false_alarm.c (F21)
// Pre-registered (M4.8 session 1, pairs) from the frozen base's outcome of this function in the probe
// internal/pending/m4.5e3/s4/probes/a17f.c (`a17q`), before this file's first run: verifies
#include <cerastes.h>
#include <stddef.h>

struct two {
  int a[4];
  int b[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool div_ok(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || 100 / a[i] >= 0;
}

int quantified(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_forall(div_ok, p->a, 4) && r == 1)
{
  (void)p;
  return 1;
}
