// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: M8: a pure function that reads K is refused (its body is a specification: a read-only block needs a holder, item 9)
// Pre-registered from record 0075 item 11 (c), item 9 (Part C2), before any run: rejected cerastes-unsupported_expression at the read
#include <cerastes.h>
#include <stddef.h>
const int K[3] = {1, 2, 3};

CERASTES_PURE int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
{
  return K[i];  // <- here
}

int main(void)
{
  return 0;
}
