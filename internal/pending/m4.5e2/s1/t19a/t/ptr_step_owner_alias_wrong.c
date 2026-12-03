// expect: error permission @ L23
// expect: error invalid-free @ L35
// expect: error leak @ L49
// mode: c23, c++20
// twin: tests/memory/ptr_step_owner_alias.c
// Pins: 0065 items 6 and 18 (audit round B, finding 3): an owning member stepped through an int ** alias (the update itself reaches no value row, as the audit found: the alias store goes through a Store the owner rules do not see), so each CONSUMER of the interior value reports it: the hand-back of a stepped member (x5: the postcondition promises the whole allocation, permission at the end of the function), free of the stepped member (x9: invalid-free at the free, the pointer is not the start of an allocation) and the end of the scope with the member still holding its block (x10: leak at the return). The positive is ptr_step_owner_alias.c
// Pre-registered from the auditor's probe o_alias2.c (x5 L26 permission, x9 L82 invalid-free, x10 L96 leak, both modes, build/m4.5e2/audit-B), before any run on the recomposed joined build
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

void x5_return_interior(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  (*pp)++;
}

int x9_free_interior_member(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  (*pp)++;
  free(s.q);
  return 0;
}

int x10_leak_member(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  (*pp)++;
  return 0;
}
