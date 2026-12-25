// expect: rejected cerastes-unsupported_declaration @ L13
// expect: rejected cerastes-unsupported_declaration @ L14
// expect: frontend-warning declared_but_not_referenced @ L14
// c-only: a `register` asm label is C only (C++17 removed `register`); platform: linux
// twin: tests/memory/reserved_name_near.c
// Pins: 0076 item 8, question 836: gcc keeps a `register` local with an asm label in the named register, so `a` and `b` are the
// same register: `b = 2` changes `a`, and a gcc binary returns 1 although the check of `a == 1` was verified (clang returns 0).
// Each declaration is refused.
#include <cerastes.h>

int main(void)
{
  register int a __asm__("ebx") = 1;  // <- here
  register int b __asm__("ebx") = 2;  // <- here
  CERASTES_CHECK(a == 1);
  return a == 1 ? 0 : 1;
}
