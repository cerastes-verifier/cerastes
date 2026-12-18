// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_assign.c
// Pins: a pointer assigned on one branch only: the first byte is claimed to be 99 whatever the flag says
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int branch(int flag)
    CERASTES_ENSURES(r, r == 99)
{
  const char *p = "ab";
  if (flag != 0) {
    p = "cd";
  }
  return p[0];  // <- here
}
