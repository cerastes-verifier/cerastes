// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_arr_member_scalars.c
// Pins: a store in `main` into an array member of a `const` structure behind a cast that drops `const`: `main` holds the block at write / 2 from program_start
#include <cerastes.h>
#include <stddef.h>

struct W {
  int t[2];
};

static const struct W G = {{1, 2}};

int main(void)
{
  int *p = (int *)&G.t[1];
  *p = 0;  // <- here
  return 0;
}
