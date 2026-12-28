// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 9 (A2): the entry value in a quantified loop invariant is the value at the function's entry, whatever stands between: an inner loop, an earlier loop, a call that keeps the member, a `break` and a `return` (the `ensures` learns it), a count the function lowers, and an entry value read where the function's `requires` initializes it, and the entry value of an enumeration member, kept while the loop writes the member beside it
// Pre-registered from record 0082 item 9 (A2): verifies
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

void keep_y(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n));

void nested(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= n && 0 <= i && i < n && cerastes_forall(kept_y, p, n))
    CERASTES_DECREASES(n - j)
    while (j < n) {
      p[j].x = i;
      j = j + 1;
    }
    i = i + 1;
  }
}

void second_loop(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 7;
    i = i + 1;
  }
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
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
  keep_y(p, n);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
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
      p[i].x = 1;
      break;
    }
    p[i].x = 0;
    i = i + 1;
  }
}

void returned(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_y, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (p[i].x == 3) {
      p[0].x = 1;
      return;
    }
    p[i].x = 0;
    i = i + 1;
  }
}

void lowered_count(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  n = n - 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(old_zero, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

void initialized(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 1)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].x = 0;
  p[0].y = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(old_is_old, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}

enum kind {
  KIND_A,
  KIND_B
};

struct Item {
  enum kind k;
  int v;
};

CERASTES_PURE bool kept_kind(int k, const struct Item *p, int m)
{
  return !(0 <= k && k < m) || p[k].k == cerastes_old(p[k].k);
}

void keeps_kind(struct Item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(kept_kind, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_kind, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].v = 0;
    i = i + 1;
  }
}
