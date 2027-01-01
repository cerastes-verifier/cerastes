// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/juliet/j_h5.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, alloca(100) is written as a local array; the sink takes the element, not the array.
// Wrong, at line 18: free of a frame buffer taken out of an array of pointers.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void sink(CERASTES_OWNING char *data)
{
  free(data);
}
int main(void)
{
  char *a[5] = {};
  char data[100] = {};
  a[2] = data;
  sink(a[2]);
  return 0;
}
