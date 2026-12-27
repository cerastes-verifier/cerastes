// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pure_unapplied.c
// Pins: beside the unapplied `pure` function, `K` by name is 5, not 6
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

const int K = 5;

CERASTES_PURE int k_of(void)
{
  return *&K;
}

int by_name(void)
    CERASTES_ENSURES(r, r == 6)
{
  return K;  // <- here
}

int main(void)
{
  return 0;
}
