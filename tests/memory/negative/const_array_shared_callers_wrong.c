// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/const_array_shared_callers.c
// Pins: two holders called in one expression: the sum claimed to be at least 3 fails (each may return 1)
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {1, 2, 3, 4};

int low(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int high(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[3 - i];
}

int main(void)
{
  int c = low(1) + high(1);
  CERASTES_CHECK(3 <= c);  // <- here
  (void)c;
  return 0;
}
