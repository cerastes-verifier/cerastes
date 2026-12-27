// expect: error postcondition @ L27
// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/forall_struct_old.c
// Pins: 0082 item 2 and 0061 item 8 (F1a) twin: the body also writes the y of the first element, so the clause that keeps every y fails; `keep_unheld` (item 4): the `ensures` reads `p[i].y` before and after under the binder and holds `p` only in the `requires`, so the read after is not framed; the clause holds whatever the two values are, so the read is the only fault (carries the lint's limit of record 0082 item 11: a framing row triggered in both states, tested against a site of the wrong clause kind, would verify it)
// Pre-registered from record 0082 item 2 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool same_y(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].y == cerastes_old(p[i].y);
}

void set_x(struct P *p, int n, int j, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= j && j < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[j].x == v && cerastes_forall(same_y, p, n))
{
  (void)n;
  p[j].x = v;
  p[0].y = 0;
} // <- here

CERASTES_PURE bool y_either(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].y <= cerastes_old(p[i].y) || p[i].y > cerastes_old(p[i].y);
}

void keep_unheld(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n))
    CERASTES_ENSURES(cerastes_forall(y_either, p, n)) // <- here
{
  (void)n;
}
