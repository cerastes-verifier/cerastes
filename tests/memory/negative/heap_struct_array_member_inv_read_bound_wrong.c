// expect: error invariant-entry @ L24
// expect: error invariant-entry @ L43
// mode: c23, c++20
// twin: tests/memory/heap_struct_array_member_inv_read.c
// Pins: F18 (i-a), the way out is not vacuous: the invariant's own lower bound on the counter is checked beside the element read through the local pointer, where the counter starts below it
// Pre-registered (M4.8 session 2), before this file's first run: invariant-entry at each invariant clause
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int v[4];
  int n;
};

int counter_below(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  int *q = p->v;
  int i = -1;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == p->v && q[0] == 1)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  int first = q[0];
  free(p);
  return first;
}

int counter_below_with_a_bound(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  int *q = p->v;
  int i = -1;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == p->v && q[0] <= 2147483647)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  int first = q[0];
  free(p);
  return first;
}
