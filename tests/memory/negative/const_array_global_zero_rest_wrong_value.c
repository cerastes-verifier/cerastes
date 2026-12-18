// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_array_global_zero_rest.c
// Pins: the zero rest claimed to be 1 at a constant index (Z[5] == 1): the check fails
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int Z[8] = {1, 2};

int at(size_t i)
    CERASTES_REQUIRES(2 <= i && i < 8)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i];
}

int main(void)
{
  int a = at(5);
  CERASTES_CHECK(Z[5] == 1);  // <- here
  (void)a;
  return 0;
}
