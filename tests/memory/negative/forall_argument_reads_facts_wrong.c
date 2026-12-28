// expect: error division-by-zero @ L24
// expect: error postcondition @ L39
// expect: error division-by-zero @ L49
// expect: error division-by-zero @ L57
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_forms.c
// Pins: 0082 item 8 (A1) twin: what a contract may rest on: a quantified clause whose count *n may be 0 gives nothing about a[0] (`divided`); a fact over the count *n says nothing about another count *m (`other_count`); a post-state clause says nothing about an element at or above the lowered count (`pop_state`), and a clause counted by s->top, which may be 0, nothing about s->items[0] although t->top is 1 (`two_structs`) (the lint's limit L2: one ghost for two states, or for two counts)
// Pre-registered from record 0082 item 8 (A1), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int divided(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4 && cerastes_forall(pos_at, a, *n))
    CERASTES_REQUIRES(100 / a[0] >= 0) // <- divided
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_reads(*n) && r == 1)
{
  (void)a;
  (void)n;
  return 1;
}

void other_count(const int *a, const int *n, const int *m)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_reads(*m) && 0 <= *n && *n <= 4 && 0 <= *m && *m <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_reads(*m) && cerastes_forall(nonneg, a, *m))
{
  (void)a;
  (void)n;
  (void)m;
} // <- other

struct stack {
  int items[4];
  int top;
};

int pop_state(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->top == 4 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_owns(*s) && s->top == cerastes_old(s->top) - 1 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(100 / (s->items[3] % 10 + 1) >= 0) // <- popstate
{
  s->top = s->top - 1;
  return 0;
}

int two_structs(const struct stack *s, const struct stack *t)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*t) && 0 <= s->top && s->top <= 4 && t->top == 1 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_REQUIRES(100 / (s->items[0] % 10 + 1) >= 0) // <- twostructs
    CERASTES_ENSURES(r, cerastes_reads(*s) && cerastes_reads(*t) && r == 0)
{
  return 0;
}
