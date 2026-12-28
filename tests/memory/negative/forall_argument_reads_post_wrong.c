// expect: error postcondition @ L33
// expect: error postcondition @ L41
// expect: error postcondition @ L49
// expect: error postcondition @ L57
// expect: error postcondition @ L64
// expect: error postcondition @ L75
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_stack.c
// Pins: 0082 item 8 (A1) twin: an ensures whose count reads memory is read in the post-state: four functions write a negative element and then count it (s->top, *n, a[0], a global scalar); `raise_only` raises s->top without writing the element (the lint's limit L3: the count read in the entry state); `other_count`: another structure's smaller count must not stand for s->top (limit L4, and a constant below 3)
// Pre-registered from record 0082 item 8 (A1), before the code
#include <cerastes.h>
#include <stddef.h>

struct stack {
  int items[4];
  int top;
};

int length;
int data[4];

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void push_negative(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->top == 0 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == 1 && cerastes_forall(nonneg, s->items, s->top))
{
  s->items[0] = -1;
  s->top = 1;
} // <- stack

void raise_by_pointer(int *a, int *n)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_owns(*n) && *n == 1 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_owns(*n) && *n == 2 && cerastes_forall(nonneg, a, *n))
{
  a[1] = -1;
  *n = 2;
} // <- pointer

void raise_by_element(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 5) && a[0] == 1 && cerastes_forall(nonneg, a + 1, a[0]))
    CERASTES_ENSURES(cerastes_owns_range(a, 5) && a[0] == 2 && cerastes_forall(nonneg, a + 1, a[0]))
{
  a[2] = -1;
  a[0] = 2;
} // <- element

void raise_by_global(void)
    CERASTES_REQUIRES(cerastes_owns(length) && cerastes_owns(data) && length == 0)
    CERASTES_ENSURES(cerastes_owns(length) && cerastes_owns(data) && length == 1 && cerastes_forall(nonneg, data, length))
{
  data[0] = -1;
  length = 1;
} // <- global

void raise_only(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->top && s->top < 4 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(cerastes_owns(*s) && s->top == cerastes_old(s->top) + 1 && cerastes_forall(nonneg, s->items, s->top))
{
  s->top = s->top + 1;
} // <- raise

void other_count(struct stack *s, const struct stack *t)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_reads(*t) && t->top == 1)
    CERASTES_ENSURES(cerastes_owns(*s) && cerastes_reads(*t) && t->top == 1 && s->top == 3 && cerastes_forall(nonneg, s->items, s->top))
{
  s->items[0] = 1;
  s->items[1] = 1;
  s->items[2] = -1;
  s->top = 3;
  (void)t;
} // <- other
