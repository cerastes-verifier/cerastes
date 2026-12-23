// expect: error out-of-bounds @ L40
// mode: c23, c++20
// `dispatch` admits `op == 3`, one past the last entry of the table.
// Derived from fnptr_table.c.
// tag::source[]
#include <cerastes.h>

typedef int op_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000);

static int increment(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x + 1;
}

static int halve(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x / 2)
{
  return x / 2;
}

static int reset(int x)
    CERASTES_ENSURES(r, r == 0)
{
  (void)x;
  return 0;
}

static op_fn *const table[] = {increment, halve, reset};

int dispatch(int op, int x)
    CERASTES_REQUIRES(0 <= op && op <= 3)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, 0 <= r && r <= 1000)
{
  return table[op](x);
}
// end::source[]

int main(void)
{
  return dispatch(2, 10);
}
