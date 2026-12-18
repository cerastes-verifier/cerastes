// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: the second byte of "abc" read through a pointer local is claimed to be 99
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int second(void)
    CERASTES_ENSURES(r, r == 99)
{
  const char *p = "abc";
  return p[1];  // <- here
}
