// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/ptr_step_member_alias_loop.c
// Pins: 0065 items 6 and 18 (audit round B2): the member stepped and not stepped back (on the first iteration): the invariant needs the whole allocation at the end of an iteration: permission at the loop's closing brace
// Pre-registered from the auditor's probe ml2__md_wrong.c (audit round B2, build/m4.5e2/audit-B2/clean; both modes, same row), before any run on the recomposed joined build
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// (d) a written invariant on p->q; interior made in the body
void md_wrong(struct buf *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && p->q == NULL)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->q = (int *)malloc(sizeof(int));
  if (p->q == NULL) {
    return;
  }
  *p->q = 1;
  int **pp = &p->q;
  [[maybe_unused]] int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (p->q == NULL || cerastes_owns_block(p->q)))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 0 && p->q != NULL) {
      (*pp)++;
    }
    a[i] = i;
    i += 1;
  }
}
