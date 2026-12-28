// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_through_pp.c
// Pins: record 0078 item 11 (b): the value read through `**pp` is K's own
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static int read_through(const int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == **pp)
{
  return **pp;
}

int main(void)
{
  int a = read_through(&gp);
  CERASTES_CHECK(a == 2);  // <- here
  return a - 1;
}
