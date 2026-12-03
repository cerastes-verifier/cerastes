// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 6 and 18 (audit round B2): an owning member reached through a pointer parameter, a loop with a written invariant on p->q (p->q == NULL || owns_block(p->q)), the member stepped and stepped back in the body: verifies
// Pre-registered from the auditor's probe ml2__md_ok.c (verified, both modes, audit round B2, build/m4.5e2/audit-B2/clean), before any run on the recomposed joined build: verifies
#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

// (d) a written invariant on p->q; interior made in the body
void md_ok(struct buf *p)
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
    if (p->q != NULL) {
      (*pp)++;
      (*pp)--;
    }
    a[i] = i;
    i += 1;
  }
}
