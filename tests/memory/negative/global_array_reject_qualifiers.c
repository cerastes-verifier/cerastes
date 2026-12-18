// L11 (a const table) is lifted by Part C2 (record 0075 item 11): it is now a valid declaration (tests/memory/const_array_global_declared.c); the comment keeps every later line number
// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-unsupported_type @ L13
// mode: c23
// c-only: _Atomic is a keyword in C only
// twin: tests/memory/global_array_declared.c
// Pins: 0063 item 2 (0059 item 2's rule for a local, for a global): a volatile element (M8) and an _Atomic element (M8) are rejected at their declarations (the const table at L11 was lifted by Part C2: record 0075 item 11) (the tag is unsupported_type as the local pins' and global_volatile.c's; to confirm at the joined run for the const table)
// Pre-registered from record 0063 item 2 (Part B), before any run: rejected
#include <cerastes.h>

const int table[3] = {1, 2, 3};
volatile int vol[2];  // <- here
_Atomic int atom[2];  // <- here

int ident(int a)
{
  return a;
}
