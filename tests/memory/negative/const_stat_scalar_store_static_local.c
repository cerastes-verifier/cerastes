// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_static_local.c
// Pins: a store through a written cast of the address of a `static const` local
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  static const int k = 12;
  int *p = (int *)&k;
  *p = 13;  // <- here
  return 0;
}

int main(void)
{
  return 0;
}
