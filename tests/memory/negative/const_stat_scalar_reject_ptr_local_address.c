// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: M8: a pointer local whose address is taken, tied to `&K` (the pointer would be read back from memory)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int f(void)
{
  const int *p = &K;  // <- here
  const int **pp = &p;
  return pp != NULL;
}

int main(void)
{
  return 0;
}
