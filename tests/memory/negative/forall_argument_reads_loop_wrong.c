// expect: error invariant-entry @ L29
// expect: error invariant-preserved @ L41
// expect: error invariant-preserved @ L54
// expect: error invariant-preserved @ L70
// expect: error invariant-preserved @ L83
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_loop.c
// Pins: 0082 item 8 (A1) twin: a quantified invariant whose count reads memory: an element below the count is negative on entry (`entry`); the body writes a negative element and then counts it, with the count as s->top, *n, a[0] and a global scalar: preserved would hold if the count were the one at the head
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

void entry(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->items[0] = -1;
  s->top = 1;
  CERASTES_INVARIANT(0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top)) // <- entry
  CERASTES_DECREASES(s->top)
  while (s->top > 0) {
    s->top = s->top - 1;
  }
}

void kept(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->top = 0;
  CERASTES_INVARIANT(0 <= s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top)) // <- kept
  CERASTES_DECREASES(4 - s->top)
  while (s->top < 4) {
    s->items[s->top] = -1;
    s->top = s->top + 1;
  }
}

void by_pointer(int *a, int *n)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_owns(*n))
{
  *n = 0;
  CERASTES_INVARIANT(0 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n)) // <- pointer
  CERASTES_DECREASES(4 - *n)
  while (*n < 4) {
    a[*n] = -1;
    *n = *n + 1;
  }
}

int length;
int data[4];

void by_element(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 5))
    CERASTES_ENSURES(cerastes_owns_range(a, 5))
{
  a[0] = 0;
  CERASTES_INVARIANT(0 <= a[0] && a[0] <= 4 && cerastes_forall(nonneg, a + 1, a[0])) // <- element
  CERASTES_DECREASES(4 - a[0])
  while (a[0] < 4) {
    a[a[0] + 1] = -1;
    a[0] = a[0] + 1;
  }
}

void by_global(void)
    CERASTES_REQUIRES(cerastes_owns(length) && cerastes_owns(data))
    CERASTES_ENSURES(cerastes_owns(length) && cerastes_owns(data))
{
  length = 0;
  CERASTES_INVARIANT(0 <= length && length <= 4 && cerastes_forall(nonneg, data, length)) // <- global
  CERASTES_DECREASES(4 - length)
  while (length < 4) {
    data[length] = -1;
    length = length + 1;
  }
}
