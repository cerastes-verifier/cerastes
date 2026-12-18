// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_array_long_64.c
// Pins: the last cell of the 64-element table claimed to be one more: the check fails
// Pre-registered from record 0075 items 11 (b) and 18 (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[64] = {1, 8, 15, 22, 29, 36, 43, 50, 57, 3, 10, 17, 24, 31, 38, 45, 52, 59, 5, 12, 19, 26, 33, 40, 47, 54, 61, 7, 14, 21, 28, 35, 42, 49, 56, 2, 9, 16, 23, 30, 37, 44, 51, 58, 4, 11, 18, 25, 32, 39, 46, 53, 60, 6, 13, 20, 27, 34, 41, 48, 55, 1, 8, 15};

int get(size_t i)
    CERASTES_REQUIRES(i < 64)
    CERASTES_ENSURES(r, 1 <= r && r <= 61)
{
  return T[i];
}

int main(void)
{
  int v = get(63);
  CERASTES_CHECK(T[63] == 16);  // <- here
  (void)v;
  return 0;
}
