// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop whose body lends a pointer to the block to a `reads` parameter and calls a holder: the loop holds the block's whole share
// Added after the group-row mutants of Part G1 (record 0078 item 4)
#include <cerastes.h>
#include <stddef.h>

static const int K = 2;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int inner(void)
    CERASTES_ENSURES(r, r == 2)
{
  return get(&K);
}

int main(void)
{
  const int *p = &K;
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5 && s == 4 * i)
  CERASTES_DECREASES(5 - i)
  while (i < 5) {
    s += get(p) + inner();
    i++;
  }
  CERASTES_CHECK(s == 20 && *p == 2);
  (void)s;
  return 0;
}
