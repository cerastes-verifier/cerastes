// expect: error precondition @ L39
// mode: c23, c++20
// A table with a hole passed to a function whose quantifier needs every element set.
// tag::source[]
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

static step_fn *const steps[] = {add_one, NULL};

CERASTES_PURE bool all_set(int i, step_fn *const *t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static int run_first(step_fn *const *t, int n, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 < n)
    CERASTES_REQUIRES(cerastes_forall(all_set, t, n))
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  return t[0](x);
}

int main(void)
{
  int a = run_first(steps, 1, 10);
  int b = run_first(steps, 2, 10);  // steps[1] is null
  return a == b;
}
// end::source[]
