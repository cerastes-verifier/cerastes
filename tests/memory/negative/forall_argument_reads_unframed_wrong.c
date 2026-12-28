// expect: error permission @ L33
// expect: error permission @ L40
// expect: error permission @ L49
// expect: error permission @ L56
// expect: error permission @ L63
// expect: error permission @ L73
// expect: error permission @ L83
// expect: error permission @ L97
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_forms.c
// Pins: 0082 item 8 (A1) twin, one fault per function: a count that reads memory that nothing holds: s->top beside reads(s->items) only, *n with no atom (requires, ensures, a `check`, a loop invariant), a member count in a loop invariant over reads(s->items), a global scalar with no atom, and a count of 5 over a member array of 4 in a requires; `keeps` does not use the value, so that the argument's own read is the one fault (the lint's limit L1: the framing row in `f__wf`)
// Pre-registered from record 0082 item 8 (A1), before the code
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

CERASTES_PURE bool keeps(int i, const int *a, int n, [[maybe_unused]] int m)
{
  return !(0 <= i && i < n) || a[i] - a[i] == 0;
}

void member(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(s->items) && cerastes_forall(keeps, s->items, 4, s->top)) // <- member
    CERASTES_ENSURES(cerastes_reads(s->items))
{
  (void)s;
}

void pointer(const int *a, [[maybe_unused]] const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(keeps, a, 4, *n)) // <- pointer
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
  // no use of n here: the value of a pointer that nothing holds is a lifetime error of its own
}

void ensures_unheld(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && *n == 0)
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_forall(keeps, a, 4, *n)) // <- ensures
{
  (void)a;
  (void)n;
}

void global(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_forall(keeps, a, 4, length)) // <- global
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  (void)a;
}

void past(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && s->top == 5 && cerastes_forall(nonneg, s->items, s->top)) // <- past
    CERASTES_ENSURES(cerastes_reads(*s))
{
  (void)s;
}

void check_unheld(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && n != NULL)
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, *n)); // <- check
  (void)a;
  (void)n;
}

void loop_count(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && n != NULL)
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(keeps, a, 4, *n)) // <- loop
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  (void)a;
  (void)n;
}

void loop_member(const struct stack *s)
    CERASTES_REQUIRES(cerastes_reads(s->items))
    CERASTES_ENSURES(cerastes_reads(s->items))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(keeps, s->items, 4, s->top)) // <- loopmember
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  (void)s;
}
