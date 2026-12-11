// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 13 (b) and 15 in C++20 (a `.cpp` file): ghost locals of an integer and a sequence type in a function of a namespace; `_of` over a ghost integer
// Pre-registered from record 0074 (Part G), before any run: verifies (twin: negative/ghost_cpp_local_wrong.cpp)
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
  CERASTES_CHECK(cerastes_seq_len(both) == 2 && cerastes_seq_at(both, 1) == x);
  CERASTES_CHECK(y == first + first);
  return y;
}

} // namespace ghosts

int use_twice(void)
{
  return ghosts::twice(3);
}
