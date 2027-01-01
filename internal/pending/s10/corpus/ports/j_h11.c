// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/juliet/j_h11.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 27: a freed block stored in a struct member is written by a callee.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct { char *a; } st;
static void use(st *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && (s->a == NULL || cerastes_owns(*s->a)))
    CERASTES_ENSURES(cerastes_reads(*s))
{
  if (s->a != NULL) {
    s->a[0] = 1;
  }
}
int main(void)
{
  st u;
  char *d = (char *)malloc(5);
  if (d == NULL) {
    exit(1);
  }
  free(d);
  u.a = d;
  use(&u);
  return 0;
}
