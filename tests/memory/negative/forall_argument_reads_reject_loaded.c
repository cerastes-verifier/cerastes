// expect: rejected cerastes-unsupported_annotation @ L35
// expect: rejected cerastes-unsupported_annotation @ L44
// expect: rejected cerastes-unsupported_annotation @ L55
// expect: rejected cerastes-unsupported_annotation @ L66
// expect: rejected cerastes-unsupported_annotation @ L75
// expect: rejected cerastes-unsupported_annotation @ L86
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_roots.c
// Pins: 0082 item 8 (A1), question 1987 (a), M8, one refused form per function: a count that is read through a pointer that is itself read from memory: a pointer member (s->hdr->len, *s->np), a global pointer (gp->n), a local pointer variable whose address is taken, a list step (s->next->top) in a loop invariant, and **pp in an ensures
// Pre-registered from record 0082 item 8 and question 1987, before the code: rejected at the line of the quantifier
#include <cerastes.h>
#include <stddef.h>

struct hdr {
  int len;
};

struct stack {
  int items[4];
  int top;
  struct hdr *hdr;
  int *np;
  struct stack *next;
};

struct stack *gp;

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void through_member(const struct stack *s, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->hdr) && cerastes_reads_range(a, 4))
    CERASTES_REQUIRES(cerastes_forall(nonneg, a, s->hdr->len)) // <- hdr
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads_range(a, 4))
{
  (void)s;
  (void)a;
}

void deref_member(const struct stack *s, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->np) && cerastes_reads_range(a, 4))
    CERASTES_REQUIRES(cerastes_forall(nonneg, a, *s->np)) // <- np
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads_range(a, 4))
{
  (void)s;
  (void)a;
}

void global_pointer(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_owns(gp) && cerastes_reads(*gp))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_owns(gp))
{
  CERASTES_CHECK(cerastes_forall(nonneg, a, gp->top)); // <- gp
  (void)a;
}

void address_taken(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  struct stack s = {{1, 2, 3, 4}, 2, NULL, NULL, NULL};
  struct stack *q = &s;
  [[maybe_unused]] struct stack **qq = &q;
  CERASTES_CHECK(cerastes_forall(nonneg, a, q->top)); // <- local
  (void)a;
}

void next_in_loop(const struct stack *s, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->next) && cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads_range(a, 4))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(nonneg, a, s->next->top)) // <- next
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
  (void)s;
  (void)a;
}

void pointer_to_pointer(int *const *pp, const int *a)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp) && cerastes_reads_range(a, 4))
    CERASTES_ENSURES(cerastes_reads(*pp) && cerastes_reads_range(a, 4) && cerastes_forall(nonneg, a, **pp)) // <- pp
{
  (void)pp;
  (void)a;
}
