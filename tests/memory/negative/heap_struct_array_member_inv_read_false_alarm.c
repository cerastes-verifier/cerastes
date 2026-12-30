// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/heap_struct_array_member_inv_read.c
// Pins: F18 (i-a), a PIN OF A FALSE ALARM (question 2209, M8): the program is right, `p->v[0]` is 1 at entry, after every iteration and after the loop. A loop invariant that reads an element of a member array of an allocated structure is reported ("this loop invariant reads `p->v[0]`, which this loop does not hold"): it fails closed. A written `cerastes_owns(*p)` in the invariant does not cure it. Way out: a local pointer to the array, `q == p->v && q[0] == 1` (../heap_struct_array_member_inv_read.c)
// Pre-registered (M4.8 session 2) from the outcome of the probe internal/pending/s20/f18/f18_i_a.c on this session's build, both modes, before this file's first run: the one error (false alarm, fail closed)
#include <cerastes.h>
#include <stdlib.h>

struct s {
  int v[4];
  int n;
};

int f(void)
{
  struct s *p = (struct s *)malloc(sizeof(struct s));
  if (p == NULL) {
    return 0;
  }
  p->v[0] = 1;
  p->n = 4;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && p->v[0] == 1)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i++;
  }
  CERASTES_CHECK(p->v[0] == 1);
  free(p);
  return 0;
}
