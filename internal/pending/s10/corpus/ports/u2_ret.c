// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/u2_ret.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the compound literal is a local filled by assignment.
// Wrong, at line 26: a function returns a copy of an owning struct; freed through the copy, written through the original.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int *p CERASTES_OWNING; };
struct o { struct s s; };
static struct o get(struct s *x)
    CERASTES_REQUIRES(cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)))
    CERASTES_ENSURES(r, cerastes_reads(*x) && (x->p == NULL || cerastes_reads(*x->p)) && r.s.p == x->p)
{
  struct o r = {};
  r.s = *x;
  return r;
}
int main(void)
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  struct o y = get(&x);
  free(y.s.p);
  if (x.p != NULL) {
    *x.p = 3;
  }
  return 0;
}
