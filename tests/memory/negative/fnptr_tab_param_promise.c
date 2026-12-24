// expect: error function-type:postcondition @ L74
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 item 21: the type promises a non-null element over the table and the implementer does not
// Written at session 6 after Part T's code; the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

[[maybe_unused]] static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

typedef int pos_fn(int x)
    CERASTES_REQUIRES(0 <= x);

static int half(int x)
    CERASTES_REQUIRES(0 <= x)
{
  return x / 2;
}

CERASTES_PURE bool all_set(int i, unop_fn *const *t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

typedef int apply_fn(unop_fn *const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n && cerastes_forall(all_set, t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));

static int apply(unop_fn *const *t, [[maybe_unused]] int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n && cerastes_forall(all_set, t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  return t[i](x);
}

typedef void fill_fn(unop_fn **t, int k)
    CERASTES_REQUIRES(cerastes_owns_range(t, 2) && 0 <= k && k < 2)
    CERASTES_ENSURES(cerastes_owns_range(t, 2) && t[k] != NULL);

static void fill(unop_fn **t, int k)
    CERASTES_REQUIRES(cerastes_owns_range(t, 2) && 0 <= k && k < 2)
    CERASTES_ENSURES(cerastes_owns_range(t, 2))
{
  t[k] = NULL;
}

typedef int first_fn(pos_fn *const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL && 0 <= x)
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

static int first(pos_fn *const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL && 0 <= x)
    CERASTES_ENSURES(cerastes_reads_range(t, 1))
{
  return t[0](x);
}

int use(void)
{
  unop_fn *tab[2] = {inc, inc};
  apply_fn *a = apply;
  int r = a(tab, 2, 1, 5);
  fill_fn *f = fill;  // <- here
  f(tab, 0);
  CERASTES_CHECK(tab[0] != NULL);
  [[maybe_unused]] int s = tab[0](3);
  pos_fn *halves[1] = {half};
  first_fn *g = first;
  [[maybe_unused]] int u = g(halves, 6);
  return r;
}

int main(void)
{
  return use() == 0;
}
