// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 7 (F3), the forms of an ordinary function's contract: a lemma that quantifies over a global array and applies a pure function with a quantified requires to it; a function without a body whose contract does (its f__wf proves it, the caller learns it); and a function with such a contract behind a pointer to a function type whose contract says less
// From audit G of Part F3 (its programs l1.c, x1.c and r3.c), before this file was run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool pos_at(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int head_of(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, r >= 0)
{
  return a[0];
}

int g[4];

CERASTES_LEMMA(
void weaken(void)
    CERASTES_REQUIRES(cerastes_reads(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_reads(g) && cerastes_forall(nonneg, g, 4) && head_of(g, 4) >= 0)
{
})

void use_lemma(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_owns(g))
{
  CERASTES_GHOST(weaken());
  CERASTES_CHECK(g[3] >= 0);
}

void elsewhere(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4) && head_of(g, 4) >= 0);

void use_elsewhere(void)
    CERASTES_REQUIRES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
    CERASTES_ENSURES(cerastes_owns(g))
{
  elsewhere();
  CERASTES_CHECK(g[2] > 0);
}

void give(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && cerastes_forall(pos_at, g, 4))
{
  g[0] = 1;
  g[1] = 1;
  g[2] = 1;
  g[3] = 1;
}

typedef void owns_fn(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));

typedef void last_fn(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g[3] > 0);

void through_weaker(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  owns_fn *f = give;
  f();
}

void through_last(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g[3] > 0)
{
  last_fn *f = give;
  f();
}
