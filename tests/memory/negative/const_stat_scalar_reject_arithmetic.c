// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: M8: pointer arithmetic on `&K`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

int f(void)
{
  const int *p = &K + 1;  // <- here
  return p != NULL;
}

int main(void)
{
  return 0;
}
