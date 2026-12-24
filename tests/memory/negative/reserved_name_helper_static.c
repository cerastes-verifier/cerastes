// expect: rejected cerastes-unsupported_declaration @ L10
// expect: frontend-warning declared_but_not_referenced @ L10
// c-only: in C++ a `static` function is mangled, so it replaces no operator
// twin: tests/memory/reserved_name_near.c
// Pins: 0076 item 8, question 836: a `static` definition replaces the operator too: gcc without optimization emits it and its
// own call of `__divti3` for `6 / y` binds to it in the object file, so the binary returns 1 although the check of the quotient
// was verified.
#include <cerastes.h>

static __int128 __divti3(__int128 a, __int128 b)  // <- here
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
