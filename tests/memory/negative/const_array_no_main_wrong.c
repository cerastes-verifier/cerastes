// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_no_main.c
// Pins: the library unit's reader with a wrong upper bound fails at its return
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
const int K[3] = {5, 6, 7};

int reader(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 5 <= r && r <= 6)
{
  return K[i];  // <- here
}

int second(void)
    CERASTES_ENSURES(r, r == 6)
{
  return K[1];
}
