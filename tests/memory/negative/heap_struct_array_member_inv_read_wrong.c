// expect: error invariant-entry @ L27
// expect: error uninitialized @ L47
// expect: error permission @ L69
// mode: c23, c++20
// twin: tests/memory/heap_struct_array_member_inv_read.c
// Pins: F18 (i-a), the way out is not vacuous: a false value of the element read through the local pointer in the invariant is reported at entry, and so is that read where the element was never given a value, or where the block is freed before the loop
// Pre-registered (M4.8 session 2), before this file's first run: invariant-entry at the invariant clause; the last two functions, added for survivors of the mutation check, were registered from probes of them (c23): uninitialized and permission at their invariant clauses
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int v[4];
  int n;
};

int f(void)
    CERASTES_ENSURES(r, r == 0 || r == 1)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  p->n = 4;
  int *q = p->v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == p->v && q[0] == 2)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  CERASTES_CHECK(p->v[0] == 1);
  int first = q[0];
  free(p);
  return first;
}

int never_written(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->n = 4;
  int *q = p->v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == p->v && q[0] <= 2147483647)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  q[0] = 0;
  int first = q[0];
  free(p);
  return first;
}

int freed_before_the_loop(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  int *q = p->v;
  int first = q[0];
  int i = 0;
  free(p);
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == p->v && q[0] == 1)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  return first;
}
