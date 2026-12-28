// expect: error invariant-entry @ L64
// expect: error invariant-entry @ L86
// expect: error invariant-entry @ L100
// expect: error postcondition @ L123
// expect: error postcondition @ L135
// expect: error permission @ L148
// expect: error uninitialized @ L163
// mode: c23, c++20
// twin: tests/memory/forall_struct_old_loop_state.c
// Pins: 0082 item 9 (A2): the entry value is the FUNCTION's, not the loop's: `inner_entry` writes y in the outer loop before the inner one, `after_loop` in an earlier loop, `called` in a call before the loop; `broken` and `returned` leave the loop after a write of y and the `ensures` does not learn it kept; `raised_count` raises the count so that the entry read passes the range held at entry (the framing row alone); `never_initialized` reads an entry value that the function's `requires` does not initialize
// Pre-registered from record 0082 item 9 and record 0065 item 14, before the run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool kept_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool kept_from(int k, const struct P *p, int lo, int m)
{
  return !(lo <= k && k < m) || p[k].y == cerastes_old(p[k].y);
}

CERASTES_PURE bool seven_below(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 7;
}

CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}

CERASTES_PURE bool old_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == 0;
}

CERASTES_PURE bool old_is_old(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == cerastes_old(p[k].y);
}

void clobber(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n));

void inner_entry(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(seven_below, p, i) && cerastes_forall(kept_from, p, i, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 7;
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n && cerastes_forall(kept_y, p, n))  // <- here
    CERASTES_DECREASES(n - j)
    while (j < n) {
      p[j].x = 0;
      j = j + 1;
    }
    i = i + 1;
  }
}

void after_loop(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(seven_below, p, i) && cerastes_forall(kept_from, p, i, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 7;
    i = i + 1;
  }
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void called(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  clobber(p, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void broken(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].x == 3) {
      p[i].y = 1;
      break;
    }
    p[i].x = 0;
    i = i + 1;
  }
}  // <- here

void returned(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].x == 3) {
      p[0].y = 1;
      return;  // <- here
    }
    p[i].x = 0;
    i = i + 1;
  }
}

void raised_count(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  n = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && cerastes_forall(old_zero, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n - 1) {
    p[i].x = 0;
    i = i + 1;
  }
}

void never_initialized(CERASTES_MUST_INIT struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].x = 0;
  p[0].y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(old_is_old, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
