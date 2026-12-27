// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: a store in `main` into a `const` array of static storage behind a cast that drops `const`: `main` holds the block at write / 2 from program_start
#include <cerastes.h>
#include <stddef.h>

static const int T[3] = {1, 2, 3};

int main(void)
{
  int *p = (int *)&T[2];
  *p = 0;  // <- here
  return 0;
}
