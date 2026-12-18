// expect: rejected cerastes-unsupported_annotation @ L11
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: S15: a reads atom on a const array is refused (the group is implicit)
// Pre-registered from record 0075 item 11 (c) (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(void)
    CERASTES_REQUIRES(cerastes_reads(K))  // <- here
{
  return K[0] - 1;
}
