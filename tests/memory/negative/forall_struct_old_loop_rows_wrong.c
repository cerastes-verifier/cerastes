// expect: error invariant-preserved @ L51
// expect: error permission @ L65
// expect: error invariant-preserved @ L78
// expect: error invariant-preserved @ L101
// expect: error permission @ L115
// mode: c23, c++20
// twin: tests/memory/forall_struct_old_loop_state.c
// Pins: 0082 items 9 and 11 (A2): `adds` claims that the filled y is still 0 beside a true claim about its entry value (the lint cannot tell an `old` added to one of two current reads); `raised` reads the entry value of y up to m, one past the range held at entry, beside a current read of the same member up to n (nor the `old` rows dropped there); `writes_kind` changes the enumeration member whose entry value the invariant claims; `swaps` claims y at or below its entry value while writing 1 over 0 (the lint cannot tell the states of the two reads exchanged); `two_clauses` has a second clause under `cerastes_old` that reads one element past the range held at entry (nor its rows standing over the first clause's conditions). Pre-registered from record 0082 items 9 and 11, before the run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

enum kind {
  KIND_A, KIND_B
};

struct Item {
  enum kind k;
  int v;
};

CERASTES_PURE bool zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == 0;
}

CERASTES_PURE bool still(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].y >= 0 && p[k].y == 0 && cerastes_old(p[k].y) >= 0);
}

CERASTES_PURE bool both(int k, const struct P *p, int lo, int hi)
{
  return !(0 <= k) || ((!(k < lo) || p[k].y == 0) && (!(k < hi) || cerastes_old(p[k].y) == 0));
}

CERASTES_PURE bool kept_kind(int k, const struct Item *p, int m)
{
  return !(0 <= k && k < m) || p[k].k == cerastes_old(p[k].k);
}

void adds(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(still, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}

void raised(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int m = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && m == n + 1 && cerastes_forall(both, p, n, m))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = m;
    i = i + 1;
  }
}

void writes_kind(struct Item *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_kind, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].k = KIND_B;
    i = i + 1;
  }
}

CERASTES_PURE bool old_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || cerastes_old(p[k].y) == 0;
}

CERASTES_PURE bool not_above(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y <= cerastes_old(p[k].y);
}

void swaps(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(not_above, p, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].y = 1;
    i = i + 1;
  }
}

void two_clauses(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n < 100 && cerastes_forall(zero, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  n = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n - 1 && cerastes_forall(old_zero, p, n - 1) && cerastes_forall(old_zero, p, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n - 1) {
    p[i].x = 0;
    i = i + 1;
  }
}
