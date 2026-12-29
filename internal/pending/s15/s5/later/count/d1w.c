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
