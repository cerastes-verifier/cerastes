// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_assign.c
// Pins: a pointer local reassigned from "abc" to "xyz": the first byte read afterwards is claimed to be the old literal's (97)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int reassign(void)
    CERASTES_ENSURES(r, r == 97)
{
  const char *p = "abc";
  p = "xyz";
  return p[0];  // <- here
}
