// expect: error division-by-zero @ L28
// expect: error division-by-zero @ L37
// expect: error division-by-zero @ L46
// mode: c23, c++20
// twin: tests/memory/forall_element_fact_returned.c
// Pins: a FALSE ALARM kept for M8 (F21, question 2209; the program is correct): a plain `ensures` that divides by one
// element of a range that the `requires` gives as positive with `cerastes_forall` reports `division-by-zero`, for a
// formal pointer, a member array and a global array
// Pre-registered (M4.8 session 1, pairs) from internal/pending/m4.5e3/s4/probes/a17f.c on the frozen base: three rows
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

int g[4];

int formal(const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(q, 4) && cerastes_forall(pos_at, q, 4))
    CERASTES_ENSURES(r, cerastes_reads_range(q, 4) && r == 1)
    CERASTES_ENSURES(100 / q[0] >= 0)  // <- here
{
  (void)q;
  return 1;
}

int member(const struct two *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_forall(pos_at, p->a, 4))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 1)
    CERASTES_ENSURES(100 / p->a[0] >= 0)  // <- here
{
  (void)p;
  return 1;
}

int global(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(r, cerastes_reads(g) && r == 1)
    CERASTES_ENSURES(100 / g[0] >= 0)  // <- here
{
  return 1;
}
