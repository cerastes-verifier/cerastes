// expect: rejected cerastes-verifier_header_name @ L7
// mode: c23, c++20
// twin: tests/vlibc/header_name_push_macro_after_include.c
// Pins: record 0083 item 10 (as built): a name in a `#pragma push_macro` or `pop_macro` is a read. `pop_macro` after the program's include restores here the definition that the shim left, and in a build the state before the include (none), so the arm below is another one there.
// Pre-registered from record 0083 item 10 before the run: the read that no include of the program precedes is the `push_macro`.
#include <stdlib.h>
#pragma push_macro("CERASTES_H")  // <- here
#include <cerastes.h>
#pragma pop_macro("CERASTES_H")

int arm(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef CERASTES_H
  return 1;
#else
  return 2;
#endif
}
