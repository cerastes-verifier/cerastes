// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: old(K[i]) is refused (K is never written, so old(K[i]) == K[i]: M8 until a test needs it)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == cerastes_old(K[i]))  // <- here
{
  return K[i];
}
