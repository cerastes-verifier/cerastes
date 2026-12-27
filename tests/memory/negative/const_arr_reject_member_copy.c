// expect: rejected cerastes-unsupported_expression @ L21
// mode: c23
// c-only: the C front end folds the element's copy into a brace-less aggregate; C++ does not fold it
// twin: tests/memory/const_arr_member_struct.c
// Pins: a copy of an element with an array member out of a `const` structure by a literal index, in an automatic initializer
#include <cerastes.h>

struct In {
  int w[2];
  int n;
};

struct Out {
  struct In v[2];
};

static const struct Out G = {{{{1, 2}, 3}, {{4, 5}, 6}}};

int main(void)
{
  struct In c = G.v[1];  // <- here
  return c.n - 6;
}
