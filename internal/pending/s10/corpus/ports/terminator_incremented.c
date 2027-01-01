// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/terminator-incremented.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the walk to the terminator is written as s += 3.
// Wrong, at line 16: the terminator is incremented, then strlen reads past.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  char b[4] = "abc";
  char *s = b;
  s += 3;
  ++*s;
  return (int)strlen(s);
}
