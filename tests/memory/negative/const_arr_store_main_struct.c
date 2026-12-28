// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a store in `main` into a `const` array of structures behind a cast that drops `const`: `main` holds the block at write / 2 from program_start
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P S[2] = {{1, 2}, {3, 4}};

int main(void)
{
  int *p = (int *)&S[1].y;
  *p = 0;  // <- here
  return 0;
}
