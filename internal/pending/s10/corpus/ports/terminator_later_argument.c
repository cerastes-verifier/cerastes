// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/terminator-later-argument.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the literal argument is a named array.
// Wrong, at line 14: a later argument of strcmp overwrites the first argument's terminator.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  char b[4] = "abc";
  char c[6] = "abcxy";
  return strcmp(b, (b[3] = 'x', c));
}
