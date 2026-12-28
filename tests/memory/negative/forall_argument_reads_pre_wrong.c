// expect: error precondition @ L76
// expect: error precondition @ L82
// expect: error precondition @ L89
// expect: error precondition @ L95
// expect: error precondition @ L104
// expect: error precondition @ L111
// expect: error precondition @ L118
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_stack.c
// Pins: 0082 item 8 (A1) twin, one fault per function: a callee's clause whose count reads memory is not met at the call, with the count as s->top, under a guard, as *n and as a[0]; `bad_raised` raises the count after its own requires (limit L3: the count read in the entry state); `bad_other` has another structure with a smaller count (limit L4); `bad_bodiless` calls a function with no body; every other clause of the callee holds
// Pre-registered from record 0082 item 8 (A1), before the code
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

CERASTES_PURE bool ge_m(int i, const int *a, int n, int m)
{
  return !(0 <= i && i < n) || a[i] >= m;
}

int peek(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 < s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r >= 0)
{
  return s->items[s->top - 1];
}

int peek_or_zero(const struct stack *s)
    CERASTES_REQUIRES(s == NULL || (cerastes_reads(*s) && 0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top)))
    CERASTES_ENSURES(r, (s == NULL || cerastes_reads(*s)) && r >= 0)
{
  if (s == NULL || s->top == 0) {
    return 0;
  }
  return s->items[s->top - 1];
}

int by_pointer(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 1 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_reads(*n) && r >= 0)
{
  return a[0];
}

int first_at_least(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_m, a, n, a[0]))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == a[0])
{
  return a[0];
}

int peek_beside(const struct stack *s, const struct stack *t)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*t) && 0 <= s->top && s->top <= 4 && 0 <= t->top && t->top <= 4)
    CERASTES_REQUIRES(cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*t) && r == 0)
{
  return 0;
}

int first_of(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 < *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(r, r >= 0);

int bad_peek(void)
{
  struct stack s = {{1, -1, 0, 0}, 2};
  return peek(&s); // <- peek
}

int bad_guard(void)
{
  struct stack s = {{-1, 0, 0, 0}, 1};
  return peek_or_zero(&s); // <- guard
}

int bad_pointer(void)
{
  int a[4] = {1, -1, 1, 1};
  int n = 2;
  return by_pointer(a, &n); // <- pointer
}

int bad_first(void)
{
  int a[3] = {2, 5, 1};
  return first_at_least(a, 3); // <- first
}

int bad_raised(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->top == 0)
    CERASTES_ENSURES(r, cerastes_owns(*s))
{
  s->items[0] = -1;
  s->top = 1;
  return peek(s); // <- raised
}

int bad_other(void)
{
  struct stack s = {{1, 1, -1, 0}, 3};
  struct stack t = {{0, 0, 0, 0}, 1};
  return peek_beside(&s, &t); // <- other
}

int bad_bodiless(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && *n == 2 && a[1] == -1)
    CERASTES_ENSURES(r, r >= 0)
{
  return first_of(a, n); // <- bodiless
}
