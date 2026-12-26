// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_no_atom_param.c
// Pins: the callee that takes `&K` returns 7: a claim of 5, the value of `K`, fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static int ignore([[maybe_unused]] const int *p)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}

int main(void)
{
  int b = ignore(&K);
  CERASTES_CHECK(b == 5);  // <- here
  (void)b;
  return 0;
}
