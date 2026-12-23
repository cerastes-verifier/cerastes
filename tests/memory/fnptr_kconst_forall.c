// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 749: a quantifier over a `K *const *`; the caller's `const` table satisfies it
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

static unop const table[3] = {inc, dec, neg};

CERASTES_PURE bool all_set(int i, unop const *t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n && cerastes_forall(all_set, t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  return t[i](x);
}

int main(void)
{
  return run(table, 3, 1, 5) == 4;
}
