// expect: error uninitialized @ L12
// mode: c23, c++20
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 item 13 (Three dimensions) and item 5: a cell of a local cube that no statement wrote is read: uninitialized (the leaf's flag row), at the read, whatever else is written (the program has no postcondition, so nothing else is reported)
// Pre-registered from record 0064 item 13 (Three dimensions) and item 5, before any run: the one error
#include <cerastes.h>

int f(void)
{
  int c[2][3][4];
  c[0][0][0] = 1;
  return c[1][2][3];  // <- here
}
