// expect: error check @ L42
// expect: error check @ L56
// expect: error check @ L69
// expect: error check @ L77
// expect: error out-of-bounds @ L89
// expect: error check @ L101
// expect: error null-dereference @ L108
// expect: error out-of-bounds @ L118
// expect: error uninitialized @ L130
// expect: error check @ L138
// mode: c23, c++20
// twin: tests/memory/forall_argument_reads_check.c
// Pins: 0082 item 8 (A1) twin, one fault per function: a second pointer changes the count between two `check`s (`second_pointer`), a call that changes it (`over_a_call`), a write of s->top after a `check` (`stale`), a global count raised past a negative element (`global_count`), a count of 5 over an array of 4 (`past`), another structure's smaller count must not stand for s->top (`other_count`), the count read through a null pointer (`null_count`), past the end of its own array (`past_index`), an element below the count that was never written (`unwritten_element`), and a[0] raised over a negative element (`element_count`)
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

int second_pointer(void)
{
  [[maybe_unused]] int a[4] = {1, 2, -3, 4};
  int count = 2;
  int *pc = &count;
  CERASTES_CHECK(cerastes_forall(nonneg, a, count));
  *pc = 3;
  CERASTES_CHECK(cerastes_forall(nonneg, a, count)); // <- second
  return count;
}

void bump(int *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && 0 <= *n && *n <= 4);

void over_a_call(const int *a, int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_owns(*n) && 0 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_owns(*n))
{
  CERASTES_CHECK(cerastes_forall(nonneg, a, *n));
  bump(n);
  CERASTES_CHECK(cerastes_forall(nonneg, a, *n)); // <- call
  (void)a;
}

void stale(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->items[0] = 1;
  s->items[1] = -1;
  s->top = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, s->items, s->top));
  s->top = 2;
  CERASTES_CHECK(cerastes_forall(nonneg, s->items, s->top)); // <- stale
}

void global_count(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_owns(length) && a[1] == -1)
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_owns(length))
{
  length = 2;
  CERASTES_CHECK(cerastes_forall(nonneg, a, length)); // <- global
  (void)a;
}

void past(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns(*s) && s->top == 5)
    CERASTES_ENSURES(cerastes_owns(*s))
{
  s->items[0] = 1;
  s->items[1] = 1;
  s->items[2] = 1;
  s->items[3] = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, s->items, s->top)); // <- past
}

void other_count(struct stack *s, struct stack *t)
    CERASTES_REQUIRES(cerastes_owns(*s) && cerastes_owns(*t))
    CERASTES_ENSURES(cerastes_owns(*s) && cerastes_owns(*t))
{
  s->items[0] = 1;
  s->items[1] = 1;
  s->items[2] = -1;
  s->top = 3;
  t->top = 1;
  CERASTES_CHECK(cerastes_forall(nonneg, s->items, s->top)); // <- other
}

void null_count(const struct stack *s, const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && (s == NULL || cerastes_reads(*s)))
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, s->top)); // <- null
  (void)s;
  (void)a;
}

void past_index(const int *a, int k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && 0 <= k && k <= 2)
    CERASTES_ENSURES(cerastes_reads_range(a, 4))
{
  [[maybe_unused]] int m[2] = {1, 2};
  CERASTES_CHECK(cerastes_forall(keeps, a, 4, m[k])); // <- index
  (void)a;
  (void)k;
}

void unwritten_element(void)
{
  [[maybe_unused]] struct stack s;
  s.items[0] = 1;
  s.items[1] = 1;
  s.items[2] = 1;
  s.top = 4;
  CERASTES_CHECK(cerastes_forall(keeps, s.items, s.top, 0)); // <- element
}

void element_count(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 5) && a[2] == -1)
    CERASTES_ENSURES(cerastes_owns_range(a, 5))
{
  a[0] = 2;
  CERASTES_CHECK(cerastes_forall(nonneg, a + 1, a[0])); // <- elementcount
}
