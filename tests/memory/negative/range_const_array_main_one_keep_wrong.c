// expect: error check @ L31
// mode: c23, c++20
// twin: tests/memory/range_const_array_main_one_keep.c
// A strengthened check behind the lend: the lend after the kept share does not cut the path (record 0081 table T-Q)
// Expected before this file's first run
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

static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  keep_slot(&K[1]);
  int r = peek(K, 4);
  CERASTES_CHECK(r == 2); // <- here
  (void)r;
  return 0;
}
