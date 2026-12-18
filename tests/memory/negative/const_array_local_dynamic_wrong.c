// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_local_dynamic.c
// Pins: the dynamic cell is n, not 3: r == 6 fails the postcondition
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int pair(int n)
    CERASTES_REQUIRES(0 <= n && n < 100)
    CERASTES_ENSURES(r, r == 6)
{
  const int a[2] = {n, 3};
  return a[0] + a[1];  // <- here
}

int main(void)
{
  int v = pair(4);
  (void)v;
  return 0;
}
