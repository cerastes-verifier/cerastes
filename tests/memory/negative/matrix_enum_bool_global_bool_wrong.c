// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/matrix_enum_bool.c
// Pins: 0064 items 3 and 9: a global matrix of `bool` holds its listed values in `main`, not a neighbour's
// Pre-registered before any run (M4.8 session 1, pairs): 1 error, `check` at the marked line
#include <cerastes.h>

static bool gb[2][2] = {{true, false}, {false, true}};

int main(void)
{
  CERASTES_CHECK(gb[0][1]);  // <- here
  return gb[0][0] ? 0 : 1;
}
