// expect: error out-of-bounds @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_local_index.c
// Pins: the bound i <= 3 reads a[3] of the three-element local: out-of-bounds at the read
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: out-of-bounds at the marked line
#include <cerastes.h>
#include <stddef.h>
int pick(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  const int a[3] = {1, 2, 3};
  return a[i];  // <- here
}

int main(void)
{
  int v = pick(2);
  (void)v;
  return 0;
}
