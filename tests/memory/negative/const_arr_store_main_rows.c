// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: a store in `main` into a `const` matrix behind a cast that drops `const`: `main` holds the block at write / 2 from program_start
#include <cerastes.h>
#include <stddef.h>

static const int M[2][2] = {{1, 2}, {3, 4}};

int main(void)
{
  int *p = (int *)&M[1][1];
  *p = 0;  // <- here
  return 0;
}
