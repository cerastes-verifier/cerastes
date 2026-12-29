// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_array_range_arg.c
// Pins: no pin of a false alarm: the program is wrong at its `return` (after a callee kept a share of a `const` array a function cannot give its own back), and the lend is the first line reported (record 0081 table T-Q, question 1925)
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

static const int K[3] = {1, 2, 3};

void lend_const(void)
{
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  int r = peek(K, 3); // <- here
  (void)r;
}
