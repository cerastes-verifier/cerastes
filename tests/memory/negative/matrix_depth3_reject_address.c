// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-unsupported_type @ L22
// expect: rejected cerastes-unsupported_type @ L29
// mode: c23, c++20
// twin: tests/memory/matrix_depth3.c
// Pins: 0064 item 13 (Three dimensions: "Carried over as written"; items 1 and 13, M8): the address of a matrix (&c[i]) and the address of a row (&c[i][j]) of a local cube, and a pointer to an array as a local (int (*p)[4] = c[0];), stay rejected as at two dimensions (array_reject_pointer_to_array_local.c): a pointer to an array is a type of a parameter only; the address of a CELL, &c[i][j][l], is the twin's
// Pre-registered from record 0064 item 13 (Three dimensions), before any run: unsupported_type at each line (the one- and two-dimensional pin prints it for the same shapes)
#include <cerastes.h>

int address_matrix(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  int c[2][3][4] = {};
  (void)&c[i];  // <- here
  return c[i][0][0];
}

int address_row(int i, int j)
    CERASTES_REQUIRES(0 <= i && i < 2 && 0 <= j && j < 3)
{
  int c[2][3][4] = {};
  (void)&c[i][j];  // <- here
  return c[i][j][0];
}

int local(void)
{
  int c[2][3][4] = {};
  [[maybe_unused]] int (*p)[4] = c[0];  // <- here
  return c[1][2][3];
}
