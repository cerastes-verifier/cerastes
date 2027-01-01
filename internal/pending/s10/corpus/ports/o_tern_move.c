// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/o_tern_move.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 21: (c ? &a : &b)->p = t; t is freed, then a.p freed again.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int *p; };
int main(int c, char **v)
{
  struct s a = {};
  struct s b = {};
  int *t = (int *)malloc(sizeof(int));
  if (t == NULL) {
    return 1;
  }
  (c ? &a : &b)->p = t;
  free(t);
  if (a.p != NULL) {
    free(a.p);
  }
  return 0;
}
