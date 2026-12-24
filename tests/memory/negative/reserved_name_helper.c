// expect: rejected cerastes-unsupported_declaration @ L9
// c-only: in C++ the definition has C++ linkage, so its name is mangled and replaces no operator
// twin: tests/memory/reserved_name_near.c
// Pins: 0076 item 8, question 836: the compilers call `__divti3` for a division of `__int128` values, so this definition
// replaces the operator: `6 / y` is 0 in a gcc or clang binary without optimization, which returns 1, while the check of the
// quotient was verified.
#include <cerastes.h>

__int128 __divti3(__int128 a, __int128 b)  // <- here
{
  (void)a;
  (void)b;
  return 0;
}

int main(int argc, char** argv)
{
  (void)argv;
  __int128 x = 6;
  __int128 y = argc > 0 ? 2 : 3;
  __int128 q = x / y;
  CERASTES_CHECK(q == 3 || q == 2);
  return q == 3 || q == 2 ? 0 : 1;
}
