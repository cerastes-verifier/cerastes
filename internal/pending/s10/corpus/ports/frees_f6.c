// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/f6.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the free stands in a callee with an owning parameter.
// Wrong, at line 23: free of the address of a member.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int a; int b; };
static void drop(CERASTES_OWNING int *p)
{
  free(p);
}
int main(void)
{
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  s->a = 0;
  s->b = 0;
  int *p = &s->b;
  drop(p);
  return 0;
}
