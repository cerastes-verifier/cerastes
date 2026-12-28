// expect: error check @ L21
// expect: error check @ L28
// expect: error check @ L38
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_global.c
// Pins: record 0078 item 11: nothing that holds a read-only block behind a pointer is vacuous (`check(false)` after the reads)
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: check at the three marked lines
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;
static const int *gq = K;
static const int *const cp = K;

static int second(void)
    CERASTES_REQUIRES(cerastes_reads(gp) && gp == K)
    CERASTES_ENSURES(r, cerastes_reads(gp))
{
  int a = gp[1];
  CERASTES_CHECK(false);  // <- here
  return a;
}

static int folded(void)
{
  int a = cp[1];
  CERASTES_CHECK(false);  // <- here
  return a;
}

int main(void)
{
  int a = gp[1];
  int b = gq[2];
  int c = second();
  int d = folded();
  CERASTES_CHECK(false);  // <- here
  return a + b + c + d;
}
