// expect: verified
// expect: native-ok
// mode: c23, c++20
// A const table of callbacks passed to a function: `step_fn *const *` keeps the table read-only.
// tag::table[]
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000);

static int add_one(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return x + 1;
}

static int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return x < 500 ? 2 * x : 1000;
}

static step_fn *const steps[] = {add_one, twice};
// end::table[]

// tag::pass[]
CERASTES_PURE bool all_set(int i, step_fn *const *t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static int run_all(step_fn *const *t, int n, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= n)
    CERASTES_REQUIRES(cerastes_forall(all_set, t, n))
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  int r = x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= r && r <= 1000)
  CERASTES_DECREASES(n - i)
  while (i < n && r < 1000) {
    r = t[i](r);
    i++;
  }
  return r;
}

int main(void)
{
  return run_all(steps, 2, 10) == 0;
}
// end::pass[]
