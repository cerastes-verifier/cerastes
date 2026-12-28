#include "mk.h"
struct P ga[2];
int global_right(int have)
{
  MAKE;
  struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) { abort(); }
  h->y = 0;
  h->x = 0;
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, h, 1)); // holds
  STEP;
  free(h);
  DROP;
  return 0;
}
int heap_wrong(int have)
{
  MAKE;
  struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) { abort(); }
  h->y = 0;
  if (have) { h->x = 0; }
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, h, 1)); // G1 unset where !have
  STEP;
  free(h);
  DROP;
  return 0;
}
int main(void)
{
  int have = 1;
  MAKE;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_zero, ga, 2))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    ga[i].y = 7;
    i = i + 1;
  }
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, ga, 2)); // holds
  STEP;
  ga[1].x = 1;
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, ga, 2)); // G2 wrong
  DROP;
  return 0;
}
