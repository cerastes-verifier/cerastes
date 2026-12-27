// expect: error division-by-zero @ L22
// expect: error division-by-zero @ L34
// mode: c23, c++20
// twin: tests/memory/forall_struct_leaf_apart.c
// Pins: 0082 item 5 (F1a) twin: y may be 0 while x is above 0, so the division by p[0].y fails; with one ghost for the two members (the unsound design of S50 a2) p[0].y would be p[0].x and the program would verify; `apart_all`: a clause over x gives nothing about y under the binder (carries the lint's limit of record 0082 item 11: an `f__wf` row moved whole to the sibling leaf, here y's row over x, would verify it)
// Pre-registered from record 0082 item 5 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool pos_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (p[i].x > 0 && p[i].y >= 0);
}

int apart(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(pos_at, p, n))
    CERASTES_REQUIRES(100 / p[0].y >= 0) // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)p;
  (void)n;
  return 1;
}

CERASTES_PURE bool y_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].y >= 0; }

int apart_all(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(pos_at, p, n))
    CERASTES_REQUIRES(cerastes_forall(y_div, p, n)) // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)p;
  (void)n;
  return 1;
}
