// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_local.c
// Pins: the local array's zero-rest element t[3] claimed to be 1 fails the check
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  const int a[3] = {1, 2, 3};
  const unsigned char t[4] = {1, 2};
  int u = t[3];
  CERASTES_CHECK(u == 1);  // <- here
  return a[0] - 1 + u;
}
