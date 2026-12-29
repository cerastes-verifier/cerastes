// expect: error check @ L28
// expect: error check @ L33
// expect: error check @ L38
// expect: error check @ L43
// expect: error precondition @ L47
// mode: c23, c++20
// twin: tests/memory/const_mem_count_lent.c
// Pins: twin: after a call that lends the local: the count plus one, `check(false)`, the member that the callee did not restate (forgotten, by the record), a caller that does not meet the `requires` (record 0078 item 10 and record 0082 item 8)
// From S15's Audit K: its program, run there on b6ab059196 (auditor-report-k.md)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct s { const int n; int items[4]; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
void setb(struct s *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && 0 <= i && i < 4 && v >= 0)
    CERASTES_REQUIRES(cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && cerastes_forall(nonneg, p->items, p->n))
{ p->items[i] = v; }
void setk(struct s *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= p->n && p->n <= 4 && 0 <= i && i < 4 && v >= 0)
    CERASTES_REQUIRES(cerastes_forall(nonneg, p->items, p->n))
    CERASTES_ENSURES(cerastes_owns(*p) && p->n == cerastes_old(p->n) && cerastes_forall(nonneg, p->items, p->n))
{ p->items[i] = v; }
int wl_after(void)
{ struct s x = {3, {1, 2, 3, -4}};
  setb(&x, 0, 5);
  CERASTES_CHECK(cerastes_forall(nonneg, x.items, 4)); // WRONG a
  return 0; }
int wl_false(void)
{ struct s x = {3, {1, 2, 3, -4}};
  setb(&x, 0, 5);
  CERASTES_CHECK(false); // WRONG b
  return 0; }
int wl_lost(void)
{ struct s x = {3, {1, 2, 3, -4}};
  setb(&x, 0, 5);
  CERASTES_CHECK(x.n == 3); // LOST c (true, not restated: by the record)
  return 0; }
int wl_k(void)
{ struct s x = {3, {1, 2, 3, -4}};
  setk(&x, 0, 5);
  CERASTES_CHECK(cerastes_forall(nonneg, x.items, x.n + 1)); // WRONG d
  return 0; }
int wl_pre(void)
{ struct s x = {4, {1, 2, 3, -4}};
  setb(&x, 0, 5); // WRONG e
  return 0; }
