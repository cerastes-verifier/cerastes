// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/void/v10.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, in standard C the read of q is defined; the wrong thing left is the leak.
// Wrong, at line 24: a struct with an owned member freed shallowly through void *: the member's block is lost.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct O { int *p; };
int main(void)
{
  struct O *o = (struct O *)malloc(sizeof(struct O));
  if (o == NULL) {
    return 0;
  }
  o->p = (int *)malloc(sizeof(int));
  int *q = o->p;
  if (q != NULL) {
    *q = 1;
  }
  void *v = o;
  free(v);
  if (q != NULL) {
    return *q;
  }
  return 0;
}
