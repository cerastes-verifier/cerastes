// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/void/w06.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 14: bytes written over a pointer member through void * then char *, then followed.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct B { int *p; };
int main(void)
{
  struct B a = {};
  void *v = &a;
  char *c = (char *)v;
  c[0] = 0x41;
  c[4] = 0x41;
  return a.p ? *a.p : 0;
}
