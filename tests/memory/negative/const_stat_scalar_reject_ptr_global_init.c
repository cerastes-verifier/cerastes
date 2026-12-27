// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_pointer_local.c
// Pins: Part P (session 4) lifts it: `&K` as a pointer global's initial value
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

static const int *gp = &K;  // <- here

int main(void)
{
  return gp == NULL;
}
