// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/p_movefree_arr.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, a guard fixes c = 1, the value of a run without arguments.
// Wrong, at line 22: a pointer put into one cell of a struct array, freed, then freed again through the cell.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct n { int *l; };
int main(int c, char **v)
{
  if (c != 1) {
    return 0;
  }
  struct n a[4] = {};
  int *k = (int *)malloc(sizeof(int));
  if (k == NULL) {
    return 1;
  }
  a[c].l = k;
  free(k);
  free(a[1].l);
  return 0;
}
