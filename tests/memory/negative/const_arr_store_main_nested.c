// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_nested.c
// Pins: a store in `main` into a nested structure of a `const` array behind a cast that drops `const`: `main` holds the block at write / 2 from program_start
#include <cerastes.h>
#include <stddef.h>

struct In {
  int b;
  int c;
};

struct E {
  int a;
  struct In in;
};

static const struct E S[2] = {{1, {2, 3}}, {4, {5, 6}}};

int main(void)
{
  int *p = (int *)&S[1].in.c;
  *p = 0;  // <- here
  return 0;
}
