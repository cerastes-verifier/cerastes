// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_null_test.c
// Pins: the null test of `&K` never takes the null branch: a holder that claims 0 fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int holder(void)
    CERASTES_ENSURES(r, r == 0)
{
  const int *p = &K;
  if (p == NULL) {
    return 0;
  }
  return *p;  // <- here
}

int main(void)
{
  return 0;
}
