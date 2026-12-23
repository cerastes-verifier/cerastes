// expect: error check @ L23
// twin: tests/memory/fnptr_ct_names.cpp
// Pins: record 0076 item 12: the type reached through a using-declaration has the typedef's contract and no more
#include <cerastes.h>
#include <cstddef>

namespace ints
{
typedef int step(int x)
    CERASTES_REQUIRES(x >= 0 && x < 100)
    CERASTES_ENSURES(r, r > x);
} // namespace ints

namespace by_declaration
{
using ints::step;
} // namespace by_declaration

int through_declaration(by_declaration::step *p)
    CERASTES_REQUIRES(p != nullptr)
{
  int r = p(3);
  CERASTES_CHECK(r > 4);  // <- here
  return r;
}
