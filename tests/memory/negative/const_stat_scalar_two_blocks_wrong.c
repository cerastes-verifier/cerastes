// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_two_blocks.c
// Pins: two blocks, `A` is 5 and `B` is 6: a claim that they read the same fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 5;
static const int B = 6;

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int main(void)
{
  int a = get(&A);
  int b = get(&B);
  CERASTES_CHECK(a == b);  // <- here
  (void)(a - b);
  return 0;
}
