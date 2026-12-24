// expect: rejected cerastes-unsupported_declaration @ L10
// c-only: a `register` asm label is C only (C++17 removed `register`)
// twin: tests/memory/reserved_name_near.c
// Pins: 0076 item 8, question 836: refused in a body that is not encoded too: no annotation applies `never`, so cerastes does
// not read its body, but another file can call it, and gcc keeps `a` in `ebx` there.
#include <cerastes.h>

CERASTES_PURE int never(int x)
{
  register int a __asm__("ebx") = x;  // <- here
  return a;
}

int main(void)
{
  return 0;
}
