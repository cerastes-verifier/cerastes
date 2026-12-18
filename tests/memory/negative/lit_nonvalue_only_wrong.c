// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/lit_nonvalue_only.c
// Pins: the same unit with a wrong postcondition (a check of the program's own claim, so the missing block is not a vacuous pass)
// Pre-registered from record 0075 item 8 (Part C1), before any run: postcondition at the marked line
#include <assert.h>
#include <cerastes.h>
#include <stddef.h>
static_assert(sizeof(int) >= 2, "int is at least 16 bits");

int next(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 2)
{
  static_assert(1 == 1, "block scope message");
  int y = x + 1;
  assert(y > 0 && y <= 101);
  return y;  // <- here
}
