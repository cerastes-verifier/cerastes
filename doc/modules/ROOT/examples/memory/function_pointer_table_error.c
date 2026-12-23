// expect: error null-dereference @ L32
// mode: c23, c++20
// A table with a hole: a call through an element needs a proof that the element is not null.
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

static int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return x < 500 ? 2 * x : 1000;
}

static step_fn *const steps[] = {add_one, NULL, twice};

int apply(int op, int x)
    CERASTES_REQUIRES(0 <= op && op < 3)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  return steps[op](x);  // steps[1] is null
}
// end::source[]
