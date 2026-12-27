// expect: error postcondition @ L31
// mode: c23, c++20
// twin: tests/memory/forall_struct_nested.c
// Pins: 0082 item 2 (F1a) twin: the second element's t.y is written where t.x must be, so the clause over t.x is not established (the leaf paths t.x and t.y are different leaves)
// Pre-registered from record 0082 item 2 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct T {
  int x;
  int y;
};

struct V {
  struct T t;
  int k;
};

CERASTES_PURE bool inner_pos(int i, const struct V *v, int n)
{
  return !(0 <= i && i < n) || v[i].t.x > 0;
}

void set_pos(struct V *v, int n)
    CERASTES_REQUIRES(cerastes_owns_range(v, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(v, n) && cerastes_forall(inner_pos, v, n))
{
  (void)n;
  v[0].t.x = 1;
  v[1].t.y = 2;
} // <- here
