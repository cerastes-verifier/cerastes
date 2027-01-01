// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/terminator-returned-into-buffer.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 15: a pointer from strchr is measured after the terminator is overwritten.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  char b[4] = "abc";
  char *s = strchr(b, 'b');
  b[3] = 'x';
  return s ? (int)strlen(s) : 0;
}
