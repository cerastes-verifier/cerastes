// expect: error check @ L19
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_cpp_local.cpp
// Pins: 0074 items 13 (b) and 15 in C++20: the `check` of the sequence's element is wrong (`at(both, 1) == x + 1`, the element is `x`)
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

namespace ghosts {

int twice(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == 2 * x)
{
  CERASTES_GHOST(int first = x);
  int y = x + x;
  CERASTES_GHOST(cerastes_seq(int) both = cerastes_seq_of(int, first, first));
  CERASTES_CHECK(cerastes_seq_len(both) == 2 && cerastes_seq_at(both, 1) == x + 1);  // <- here
  CERASTES_CHECK(y == first + first);
  return y;
}

} // namespace ghosts

int use_twice(void)
{
  return ghosts::twice(3);
}
