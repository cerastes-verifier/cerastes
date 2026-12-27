// expect: error permission @ L16
// mode: c23, c++20
// twin: tests/memory/const_conv_sums_dead_branch.c
// Pins: the same store in a branch that is reached holds one const share and fails
// Pre-registered from record 0078 and Audit C (S1, N5), before these files were first run
#include <cerastes.h>
#include <stddef.h>

int f(void)
{
  const int a = 1;
  const int b = 2;
  const int *p = &a;
  const int *q = &b;
  if (p != q) {
    *(int *)p = 5;  // <- here
  }
  return a;
}
