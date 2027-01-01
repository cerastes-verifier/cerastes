// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/void/v01.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 15: void * cast back to another struct type, whose pointer member is followed.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct A { int x; };
struct B { int *p; };
int main(void)
{
  struct A a = {1};
  void *v = &a;
  struct B *b = (struct B *)v;
  return b->p ? *b->p : 0;
}
