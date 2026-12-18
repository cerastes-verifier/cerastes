// expect: rejected cerastes-unsupported_annotation @ L12
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a read of K in a function's decreases is refused
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: rejected cerastes-unsupported_annotation at the clause
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};

int f(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_DECREASES(K[i])  // <- here
{
  return i;
}

int main(void)
{
  return K[0] - 1;
}
