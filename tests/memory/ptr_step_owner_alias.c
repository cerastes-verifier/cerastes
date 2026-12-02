// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 6 and 18 (audit round B, finding 3): an owner in memory stepped through an int ** alias, and the alias route's correct uses: an owning member of a local structure stepped ((*pp)++) and stepped back ((*pp)--) before it is freed (the auditor's x2), the same member reached through a pointer parameter and handed back (x3), and the interior only while a copy of the start (keep) is held, then freed and nulled (x4). A store through an alias reaches no value row at the update; the consumers report the interior value (the twin, tests/memory/negative/ptr_step_owner_alias_wrong.c)
// Pre-registered from the auditor's probe o_alias.c (x2 to x4 verify, both modes, build/m4.5e2/audit-B), before any run on the recomposed joined build: verifies
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

int x2_member_local_alias(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  (*pp)++;
  (*pp)--;
  free(s.q);
  return 0;
}

void x3_member_ptr_alias(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int **pp = &p->q;
  (*pp)++;
  (*pp)--;
}

int x4_member_local_alias_leak(void)
{
  struct buf s;
  s.n = 0;
  s.q = (int *)malloc(sizeof(int));
  if (s.q == NULL) {
    return -1;
  }
  int **pp = &s.q;
  int *keep = *pp;
  (*pp)++;
  free(keep);
  s.q = NULL;
  return 0;
}
