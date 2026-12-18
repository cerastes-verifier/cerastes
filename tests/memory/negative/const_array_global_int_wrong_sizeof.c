// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: sizeof K / sizeof K[0] is 4: claimed 5 fails the check
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
const int K[4] = {3, 1, 4, 1};

int get(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int main(void)
{
  int a = get(0);
  CERASTES_CHECK(sizeof K / sizeof K[0] == 5);  // <- here
  (void)a;
  return 0;
}
