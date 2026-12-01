// expect: rejected cerastes-unsequenced_modification @ L11
// mode: c23, c++20
// twin: tests/memory/matrix_depth3_sequencing.c
// Pins: 0064 items 13 (Three dimensions) and 11 (0059 item 9): the same cell of a NAMED cube named twice with a write, c[1][2][3] = c[1][2][3]++, is `unsequenced_modification` as a[0] = a[0]++ and m[1][1] = m[1][1]++ are (GCC -Wsequence-point at -Wall in both modes), not left to the path-precise row; the twin's c[0][0][0] = c[0][0][1]++ is accepted
// Pre-registered from record 0064 items 13 and 11 (and the one-dimensional pin array_reject_a_0_eq_a_0_postinc.c), before any run: unsequenced_modification at the line
#include <cerastes.h>

int f(void)
{
  int c[2][3][4] = {};
  c[1][2][3] = c[1][2][3]++;  // <- here
  return c[0][0][0];
}
