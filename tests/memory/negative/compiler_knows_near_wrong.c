// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: the twin of compiler_knows_near.c: the names that stay accepted are still verified.
#include <cerastes.h>

static int my_abs(int abs)
    CERASTES_REQUIRES(-100 <= abs && abs <= 100)
    CERASTES_ENSURES(r, r == (abs < 0 ? -abs : abs))
{
  return abs < 0 ? -abs : abs;
}

static int is_alpha(int index)
    CERASTES_ENSURES(r, r == index)
{
  return index;
}

int main(void)
{
  int end = my_abs(-3);
  int stdout = is_alpha(end);
  CERASTES_CHECK(stdout == 4);  // <- here
  return stdout == 3 ? 0 : 1;
}
