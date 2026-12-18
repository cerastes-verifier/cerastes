// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: K[2] is 4: a constant-index read claimed to be 5 fails the check (C: the folded read is the initializer's cell, rule E; C++: the memory read of the cell's value row)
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
  int a = get(2);
  int b = K[2];
  CERASTES_CHECK(b == 5);  // <- here
  (void)a;
  return (int)(b - b);
}
