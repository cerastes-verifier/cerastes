// expect: error permission @ L15
// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: a store through a written cast into a matrix cell and through a row pointer
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const int M[3][2] = {{1, 2}, {3}, {5, 6}};

void cell(void)
{
  int *e = (int *)&M[1][1];
  *e = 9;  // <- here
}

void row(void)
{
  int *r = (int *)M[2];
  r[0] = 9;  // <- here
}

int main(void)
{
  return M[0][0] - 1;
}
