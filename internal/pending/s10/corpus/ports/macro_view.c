// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/round13/macro-view.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the macro is written out once.
// Wrong, at line 20: a struct holds a pointer to an inner block's array and is indexed after the block.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { const char *p; size_t n; };
int main(void)
{
  int r = 0;
  {
    struct S s = {};
    {
      char b[4] = {1, 2, 3, 4};
      s.p = b;
      s.n = 4;
    }
    r = s.p[3];
  }
  return r - 4;
}
