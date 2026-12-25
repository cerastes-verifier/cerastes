// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/const_conv_pure_arg.c
// Pins: the value read through the dropping cast is the frozen local's, so a claim of another value fails
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe a02), before this file was first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int f(void)
{
  const int x = 5;
  const int *q = &x;
  CERASTES_CHECK(get((int *)q) == 6);  // <- here
  return *q;
}
