// expect: error check @ L26
// expect: error check @ L36
// expect: error invariant-preserved @ L45
// expect: error check @ L63
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_index.c
// Pins: 0082 item 8 (A1) twin, Audit C's should-fix 1, one fault per function: a[a[0]] counts past a negative element (`first`), after a write that moves the index (`moved`), in a loop body that moves it (`loop`, the invariant no longer preserved), and s->items[s->top] after s->top moved (`member`)
// Pre-registered from record 0082 item 8 (A1) before the first run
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

int first(void)
{
  int a[4] = {1, 2, 1, 0};
  [[maybe_unused]] int b[4] = {1, -1, 1, 1};
  CERASTES_CHECK(cerastes_forall(nonneg, b, a[a[0]])); // <- first
  return a[0];
}

int moved(void)
{
  int a[4] = {2, 2, 1, 0};
  [[maybe_unused]] int b[4] = {1, -1, 1, 1};
  CERASTES_CHECK(cerastes_forall(nonneg, b, a[a[0]]));
  a[0] = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, b, a[a[0]])); // <- moved
  return a[0];
}

int loop(void)
{
  int a[4] = {2, 2, 1, 0};
  [[maybe_unused]] int b[4] = {1, -1, 1, 1};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && 0 <= a[0] && a[0] <= 3 && a[1] == 2 && cerastes_forall(nonneg, b, a[a[0]])) // <- loop
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    a[0] = 1;
    i = i + 1;
  }
  return a[0];
}

void member(struct stack *s, const struct stack *t)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*t) && t->items[0] == 1 && t->items[1] == -1)
    CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*t))
{
  s->items[0] = 1;
  s->items[1] = 2;
  s->top = 0;
  CERASTES_CHECK(cerastes_forall(nonneg, t->items, s->items[s->top]));
  s->top = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, t->items, s->items[s->top])); // <- member
}
