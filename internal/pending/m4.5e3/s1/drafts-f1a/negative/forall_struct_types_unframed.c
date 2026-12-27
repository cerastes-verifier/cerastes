// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/forall_struct_types.c
// Pins: 0082 item 4 (F1a) twin: only the range of the other structure type is owned, so the read p[i].x under the binder is not framed (a site of another type gives no disjunct)
// Pre-registered from record 0082 item 4 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct R {
  int x;
  int y;
};

CERASTES_PURE bool px_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void pick(const struct P *p, struct R *s, int n)
    CERASTES_REQUIRES(cerastes_owns_range(s, n) && 0 < n && cerastes_forall(px_pos, p, n)) // <- here
{
  (void)p;
  (void)n;
  s[0].x = -1;
}
