// expect: error precondition @ L31
// mode: c23, c++20
// twin: tests/memory/forall_struct_two_leaves.c
// Pins: 0082 item 3 (F1a) twin: the caller's local array has one element whose y is below its x, so the callee's quantified requires is not met at the call
// Pre-registered from record 0082 item 3 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y);
}

int upper(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && cerastes_forall(ordered_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r)
{
  (void)n;
  return p[2].y;
}

int caller(void)
    CERASTES_ENSURES(r, 0 <= r)
{
  struct P v[3] = {{0, 1}, {2, 1}, {2, 3}};
  return upper(v, 3); // <- here
}
