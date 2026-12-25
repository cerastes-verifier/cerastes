// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/const_conv_ptrptr.c
// Pins: a write through `(int **)` into a frozen `int *const` local
// Pre-registered from record 0078 item 3 (Part C), before any run
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  int x = 1;
  int y = 2;
  int *const p = &x;
  int **pp = (int **)&p;
  *pp = &y;  // <- here
}
