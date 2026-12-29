// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/range_const_array_main_one_keep.c
// Pins: PIN, fail closed, record 0081 table T-Q (question 1925), home internal/notes/m8.md: the program is CORRECT and is refused. In `main`, two keeps of one non-first element of a `const` array, then the whole array is lent: nothing is built for read-only blocks, so the lend asks for the first slot's share.
// Expected from record 0081 table T-Q's spike, before this file's first run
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
  keep_slot(&K[1]);
  int r = peek(K, 4); // <- here
  CERASTES_CHECK(r == 1);
  (void)r;
  return 0;
}
