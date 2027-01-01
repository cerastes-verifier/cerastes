// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/terminator-noescape-alias.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 20: the terminator is overwritten through a second name of the buffer before strlen.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

static size_t f(const char *s, char *b)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_owns_range(b, 4))
    CERASTES_ENSURES(cerastes_string(s) && cerastes_owns_range(b, 4))
{
  b[3] = 'x';
  return strlen(s);
}
int main(void)
{
  char b[4] = "abc";
  return (int)f(b, b);
}
