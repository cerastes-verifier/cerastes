// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/forall_struct_neighbours.c
// Pins: 0082 item 4 (F1a) twin: the guard allows i == n - 1, so p[i + 1].x reads one element past the range that the reads_range frames
// Pre-registered from record 0082 item 4 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool up_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x <= p[i + 1].x;
}

void sorted(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(up_at, p, n)) // <- here
{
  (void)p;
  (void)n;
}
