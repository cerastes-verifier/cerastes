// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0076 item 8, question 839: what stays accepted beside the refusals: names near those of the built-in ones (`my_abs`,
// `is_alpha`, `end`), and locals and parameters called `abs`, `index` and `stdout`, which have no symbol of those names.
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
  CERASTES_CHECK(stdout == 3);
  return stdout == 3 ? 0 : 1;
}
