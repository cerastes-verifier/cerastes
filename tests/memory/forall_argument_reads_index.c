// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 8 (A1), Audit C's should-fix 1: a count whose address holds an index that itself reads memory, taken where the site takes such an index outside a quantifier: a[a[0]] of a local array in a `check` and in a loop invariant, each also after a write that moves the index, and s->items[s->top] in a `check`
// Pre-registered from record 0082 item 8 (A1) before the first run: verifies
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int local_check(void)
{
  int a[4] = {2, 2, 1, 0};
  [[maybe_unused]] int b[4] = {1, -1, 1, 1};
  CERASTES_CHECK(cerastes_forall(nonneg, b, a[a[0]]));
  a[0] = 3;
  CERASTES_CHECK(cerastes_forall(nonneg, b, a[a[0]]));
  return a[0];
}

int local_loop(void)
{
  int a[4] = {2, 2, 1, 0};
  [[maybe_unused]] int b[4] = {1, -1, 1, 1};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && 0 <= a[0] && a[0] <= 3 && a[3] == 0 && cerastes_forall(nonneg, b, a[a[0]]))
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    a[0] = 3;
    i = i + 1;
  }
  return a[0];
}

void member_check(struct stack *s, [[maybe_unused]] const struct stack *t)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*t) && t->items[0] == 1 && t->items[1] == -1)
    CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*t))
{
  s->items[0] = 1;
  s->items[1] = 0;
  s->top = 0;
  CERASTES_CHECK(cerastes_forall(nonneg, t->items, s->items[s->top]));
  s->top = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, t->items, s->items[s->top]));
}
