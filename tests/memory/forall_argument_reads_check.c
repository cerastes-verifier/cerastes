// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 8 (A1): a `check` whose count reads memory: after writes that shrink the count, in a local whose address is taken (read by name and through the pointer), a global scalar, a[0] beside the offset argument a + 1, a local pointer and a local variable of the argument assigned between checks, and a loop whose first clause counts by a member read through a local pointer
// Pre-registered from record 0082 item 8 (A1), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

int length;

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void after_writes(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->items[0] = 1;
  s->items[1] = 2;
  s->top = 2;
  CERASTES_CHECK(cerastes_forall(nonneg, s->items, s->top));
  s->items[1] = -1;
  s->top = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, s->items, s->top));
}

int local_count(void)
{
  [[maybe_unused]] int a[4] = {1, 2, -3, 4};
  int count = 2;
  int *pc = &count;
  CERASTES_CHECK(cerastes_forall(nonneg, a, count));
  CERASTES_CHECK(cerastes_forall(nonneg, a, *pc));
  *pc = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, a, count));
  return count;
}

void global_count(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_owns(length) && cerastes_forall(nonneg, a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_owns(length))
{
  length = 4;
  CERASTES_CHECK(cerastes_forall(nonneg, a, length));
  (void)a;
}

void length_prefixed(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 5) && 0 <= a[0] && a[0] <= 4 && cerastes_forall(nonneg, a + 1, a[0]))
    CERASTES_ENSURES(cerastes_reads_range(a, 5))
{
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, a[0]));
  (void)a;
}

void moved_pointer(const struct stack *p, const struct stack *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*r) && p->top == 4 && r->top == 1)
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*r))
{
  [[maybe_unused]] int a[4] = {1, 2, 3, -4};
  [[maybe_unused]] const struct stack *q = p;
  q = r;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top));
  [[maybe_unused]] int n = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top + n));
  n = 0;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top + n));
}

int written_before_loop(void)
{
  [[maybe_unused]] int a[4] = {1, 2, 3, 4};
  struct stack x;
  struct stack y;
  x.top = 1;
  y.top = 2;
  [[maybe_unused]] const struct stack *q = &x;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top));
  q = &y;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top));
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(nonneg, a, q->top) && 0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return y.top;
}
