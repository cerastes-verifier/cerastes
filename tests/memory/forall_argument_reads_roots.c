// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 8 (A1): what a count may be read from besides a parameter's own member: a local pointer variable in a `check` and a loop invariant, the result, a named global structure (also passed to a callee), a member of a member, the `requires` of a function with no body; `bool` and `unsigned` counts; two counts read from memory in one clause
// Pre-registered from record 0082 item 8 (A1), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct window {
  int items[4];
  int lo;
  int top;
  unsigned used;
  bool on;
};

struct outer {
  struct window w;
};

struct window shared;

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool below_u(int i, const int *a, unsigned n)
{
  return !(0 <= i && (unsigned)i < n) || a[i] >= 0;
}

CERASTES_PURE bool in_window(int i, const int *a, int lo, int hi)
{
  return !(lo <= i && i < hi) || a[i] >= 0;
}

CERASTES_PURE bool first_if(int i, const int *a, bool on)
{
  return !(i == 0 && on) || a[i] >= 0;
}

void local_pointer(void)
{
  struct window w = {{1, 2, -3, 4}, 0, 2, 2u, true};
  [[maybe_unused]] struct window *q = &w;
  CERASTES_CHECK(cerastes_forall(nonneg, q->items, q->top));
  CERASTES_CHECK(cerastes_forall(below_u, q->items, q->used));
  CERASTES_CHECK(cerastes_forall(first_if, q->items, q->on));
  CERASTES_CHECK(cerastes_forall(in_window, q->items, q->lo, q->top));
}

void local_pointer_loop(void)
{
  struct window w = {{1, 2, 3, 4}, 0, 4, 4u, true};
  [[maybe_unused]] struct window *q = &w;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q->top == 4 && cerastes_forall(nonneg, q->items, q->top))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
}

void two_counts(const struct window *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 <= s->lo && s->lo <= s->top && s->top <= 4)
    CERASTES_REQUIRES(cerastes_forall(in_window, s->items, s->lo, s->top))
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_forall(in_window, s->items, s->lo, s->top))
{
  (void)s;
}

void nested(const struct outer *o)
    CERASTES_REQUIRES(cerastes_reads(*o) && 0 <= o->w.top && o->w.top <= 4)
    CERASTES_REQUIRES(cerastes_forall(nonneg, o->w.items, o->w.top))
    CERASTES_ENSURES(cerastes_reads(*o) && cerastes_forall(nonneg, o->w.items, o->w.top))
{
  (void)o;
}

int window_first(const struct window *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && 0 < s->top && s->top <= 4 && cerastes_forall(nonneg, s->items, s->top))
    CERASTES_ENSURES(r, cerastes_reads(*s) && r >= 0)
{
  return s->items[0];
}

int use_shared(void)
    CERASTES_REQUIRES(cerastes_owns(shared) && 0 < shared.top && shared.top <= 4 && cerastes_forall(nonneg, shared.items, shared.top))
    CERASTES_ENSURES(r, cerastes_owns(shared) && r >= 0)
{
  return window_first(&shared);
}

const int *same_count(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 <= *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(r, r == n && cerastes_reads_range(a, 4) && cerastes_reads(*r) && 0 <= *r && *r <= 4 && cerastes_forall(nonneg, a, *r))
{
  (void)a;
  return n;
}

int first_of(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 < *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && cerastes_reads(*n) && r >= 0);

int call_bodiless(const int *a, const int *n)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && 0 < *n && *n <= 4 && cerastes_forall(nonneg, a, *n))
    CERASTES_ENSURES(r, r >= 0)
{
  return first_of(a, n);
}

void fill_used(struct window *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s) && s->used == 4u && cerastes_forall(below_u, s->items, s->used))
{
  s->used = 0u;
  CERASTES_INVARIANT(s->used <= 4u && cerastes_forall(below_u, s->items, s->used))
  CERASTES_DECREASES(4u - s->used)
  while (s->used < 4u) {
    s->items[s->used] = 1;
    s->used = s->used + 1u;
  }
}
