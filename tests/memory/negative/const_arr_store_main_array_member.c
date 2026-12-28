// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_member_arrays.c
// Pins: a store in `main` into an array member of an element of a `const` array behind a cast that drops `const`: `main` holds the block at write / 2 from program_start
#include <cerastes.h>
#include <stddef.h>

struct E {
  int a;
  int v[2];
};

static const struct E S[2] = {{1, {2, 3}}, {4, {5, 6}}};

int main(void)
{
  int *p = (int *)&S[1].v[1];
  *p = 0;  // <- here
  return 0;
}
