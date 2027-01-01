// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/f8.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 12: free of a string literal through a cast.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int main(void)
{
  const char *p = "x";
  free((void *)p);
  return 0;
}
