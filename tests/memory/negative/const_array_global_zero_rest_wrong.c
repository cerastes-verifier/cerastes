// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/memory/const_array_global_zero_rest.c
// Pins: the zero rest is only for the cells after the list: at(i) for i from 1 is not always 0 (Z[1] is 2): the postcondition fails at the return
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int Z[8] = {1, 2};

int at(size_t i)
    CERASTES_REQUIRES(1 <= i && i < 8)
    CERASTES_ENSURES(r, r == 0)
{
  return Z[i];  // <- here
}

int main(void)
{
  int a = at(5);
  CERASTES_CHECK(Z[1] == 2);
  (void)a;
  return 0;
}
