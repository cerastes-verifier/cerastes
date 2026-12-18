// expect: rejected cerastes-unsupported_expression @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: a cast of K's address to a non-const pointer is refused (the pointer conversion rule 24459: a conversion to or from a pointer type); C-style cast, both modes
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_expression at the cast
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
{
  int *p = (int *)K;  // <- here
  return p[0];
}
