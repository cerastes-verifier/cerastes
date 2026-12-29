// expect: error check @ L25
// expect: error check @ L34
// expect: error check @ L44
// mode: c23
// c-only: C++ has no `malloc` or `cerastes_owns_block` of a structure with a `const` member (record 0078 item 10: M5 brings `new`)
// twin: tests/memory/const_mem_count_heap.c
// Pins: twin: over a heap object after a call: a count past the clause's, `check(false)`, the count raised by the owner through a cast (record 0078 item 10 and record 0082 item 8)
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
int hp_w1(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) { return 0; }
  *(int *)&p->n = 3; p->items[0] = 1; p->items[1] = 2; p->items[2] = 3; p->items[3] = -4;
  setb(p, 0, 5);
  CERASTES_CHECK(cerastes_forall(nonneg, p->items, 4)); // WRONG a
  free(p);
  return 0; }
int hp_w2(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) { return 0; }
  *(int *)&p->n = 3; p->items[0] = 1; p->items[1] = 2; p->items[2] = 3; p->items[3] = -4;
  setb(p, 0, 5);
  CERASTES_CHECK(false); // WRONG b
  free(p);
  return 0; }
int hp_w3(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) { return 0; }
  *(int *)&p->n = 3; p->items[0] = 1; p->items[1] = 2; p->items[2] = 3; p->items[3] = -4;
  setb(p, 0, 5);
  *(int *)&p->n = 4;
  CERASTES_CHECK(cerastes_forall(nonneg, p->items, p->n)); // WRONG c
  free(p);
  return 0; }
