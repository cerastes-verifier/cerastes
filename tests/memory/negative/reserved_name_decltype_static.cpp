// expect: rejected cerastes-unsupported_declaration @ L13
// expect: frontend-warning declared_but_not_referenced @ L14
// twin: tests/memory/reserved_name_mangled.cpp
// Pins: 0076 item 8, question 836: as reserved_name_typedef_static.cpp, with the type taken by `decltype` from another
// function.
#include <cerastes.h>

__int128 other(__int128 a, __int128 b)
{
  (void)b;
  return a;
}
extern "C" { static decltype(other) __divti3; }  // <- here
static __int128 __divti3(__int128 a, __int128 b)
{
  (void)a;
  (void)b;
  return 0;
}

int main()
{
  __int128 y = 3;
  __int128 z = 6 / y;
  CERASTES_CHECK(z == 2);
  return z == 2 ? 0 : 1;
}
