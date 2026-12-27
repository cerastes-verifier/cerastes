// expect: error precondition @ L35
// mode: c++20
// twin: tests/memory/forall_struct_namespace.cpp
// Pins: 0082 item 2 (F1a) twin: the second element's x is 0, so the callee's quantified requires is not met at the call
// Pre-registered from record 0082 item 2 (F1a), before the code
#include <cerastes.h>
#include <cstddef>

namespace geo {

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

int first(const P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 < r)
{
  (void)n;
  return p[0].x;
}

} // namespace geo

int caller()
    CERASTES_ENSURES(r, 0 < r)
{
  geo::P v[2] = {{1, 0}, {0, 0}};
  return geo::first(v, 2); // <- here
}
