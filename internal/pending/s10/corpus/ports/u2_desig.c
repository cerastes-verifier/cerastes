// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/u2_desig.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the initializer {.s = x} is an assignment to the member.
// Wrong, at line 19: a designated initializer copies an owning struct; freed through the copy, written through the original.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int *p CERASTES_OWNING; };
struct o { int k; struct s s; };
int main(void)
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  struct o y = {};
  y.s = x;
  free(y.s.p);
  if (x.p != NULL) {
    *x.p = 3;
  }
  return 0;
}
