// expect: error null-dereference @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_forall_call.c
// Pins: R2 R6: without the quantifier a table's reader knows nothing of an element
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PURE bool all_set(int i, unop_fn **t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static int run(unop_fn **t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  return t[i](x);  // <- here
}

int main(void)
{
  unop_fn *t[2] = {inc, dec};
  return run(t, 2, 1, 5) == 4;
}
