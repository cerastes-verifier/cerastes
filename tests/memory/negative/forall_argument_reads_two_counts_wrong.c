// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_roots.c
// Pins: 0082 item 8 (A1) twin, a carrier for a limit of the lint (one local used for two arguments of a `check`): the claim over [p->lo, p->top) is false at a[3], and would hold if both parameters read the same count
// Pre-registered from record 0082 item 8 (A1) before the first run: check
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
  int lo;
};

CERASTES_PURE bool between(int i, const int *a, int lo, int hi)
{
  return !(lo <= i && i < hi) || a[i] >= 0;
}

void two_counts(const struct stack *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && p->lo == 1 && p->top == 4)
    CERASTES_ENSURES(cerastes_reads(*p))
{
  (void)p;
  [[maybe_unused]] int a[4] = {1, 2, 3, -4};
  CERASTES_CHECK(cerastes_forall(between, a, p->lo, p->top)); // <- two
}
