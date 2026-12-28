// expect: error check @ L35
// expect: error check @ L46
// expect: error check @ L57
// expect: error uninitialized @ L69
// expect: error uninitialized @ L79
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_check.c
// Pins: 0082 item 8 (A1) twin, Audit CL (B1 to B3), one fault per function: a count read after an assignment that changes what it names, which the check after it must use: a local pointer moved from a smaller count to a larger one before a `check` (`moved`) and between two checks (`between`), a local variable of the argument (p->top + n) assigned between two checks (`added`), a second check over a count never written (`unwritten_after`), and a loop whose first invariant clause counts by a local structure's count never written (`first_clause`)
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

CERASTES_PURE bool keeps(int i, const int *a, int n, [[maybe_unused]] int m)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

void moved(const struct stack *p, const struct stack *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*r) && p->top == 0 && r->top == 4)
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*r))
{
  [[maybe_unused]] int a[4] = {1, 2, 3, -4};
  [[maybe_unused]] const struct stack *q = p;
  q = r;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top)); // <- moved
}

void between(const struct stack *p, const struct stack *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*r) && p->top == 1 && r->top == 4)
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads(*r))
{
  [[maybe_unused]] int a[4] = {1, 2, 3, -4};
  [[maybe_unused]] const struct stack *q = p;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top));
  q = r;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top)); // <- between
}

void added(const struct stack *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && p->top == 1)
    CERASTES_ENSURES(cerastes_reads(*p))
{
  [[maybe_unused]] int a[4] = {1, 2, 3, -4};
  [[maybe_unused]] int n = 0;
  CERASTES_CHECK(cerastes_forall(nonneg, a, p->top + n));
  n = 3;
  CERASTES_CHECK(cerastes_forall(nonneg, a, p->top + n)); // <- added
}

int unwritten_after(void)
{
  [[maybe_unused]] int a[4] = {1, 2, 3, 4};
  struct stack x;
  struct stack y;
  x.top = 1;
  [[maybe_unused]] const struct stack *q = &x;
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, q->top));
  q = &y;
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, q->top)); // <- unwritten
  y.top = 1;
  return y.top;
}

int first_clause(void)
{
  [[maybe_unused]] int a[4] = {1, 2, 3, 4};
  struct stack st;
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(keeps, a, 4, st.top) && 0 <= i && i <= 2) // <- first
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  st.top = 0;
  return st.top;
}
