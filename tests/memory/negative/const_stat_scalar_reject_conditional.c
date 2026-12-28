// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: M8: `&K` in an arm of a `?:`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A = 1;
static const int B = 2;

int pick(int c)
{
  const int *p = c != 0 ? &A : &B;  // <- here
  return *p;
}

int main(void)
{
  return 0;
}
