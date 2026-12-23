// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/heldgroup_alias_reads_holder_callee.c
// Pins: the same program with a check in the branch of a value the array's first element does not have (it is 1): one `check` error
// Pre-registered from record 0075 item 9 (Amended in S16, Commit R-D: conditions (T) and (H)), before any run of the second build: check at the marked line, that error alone
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int getk(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  int i = 0;
  (void)K[i];
  return *p;
}

int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  const int *k = K;
  if (p == k) {
    int v = getk(p);
    CERASTES_CHECK(v == 2);  // <- here
    return v;
  }
  return *p;
}

int main(void)
{
  return 0;
}
