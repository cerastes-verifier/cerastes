// expect: verified
// expect: native-ok
// mode: c23, c++20
// Tables of callbacks: a const table, a table filled at run time, and a function that returns one of them.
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

// tag::call[]
int apply(int op, int x)
    CERASTES_REQUIRES(0 <= op && op < 2)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return steps[op](x);
}
// end::call[]

// tag::forall[]
CERASTES_PURE bool all_set(int i, step_fn **t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static int run_one(step_fn **t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_REQUIRES(cerastes_forall(all_set, t, n))
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  (void)n;
  return t[i](x);
}
// end::forall[]

// tag::fill[]
static int run_filled(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  step_fn *table[4] = {0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && cerastes_forall(all_set, table, i))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    table[i] = steps[i % 2];
    i++;
  }
  return run_one(table, 4, 3, x);
}
// end::fill[]

// tag::result[]
static step_fn *pick(int op)
    CERASTES_ENSURES(r, r != NULL)
{
  if (op == 1) {
    return twice;
  }
  return add_one;
}

int main(void)
{
  int a = apply(1, 10);
  int b = run_filled(10);
  int c = pick(0)(10);
  return a + b + c == 0;
}
// end::result[]
