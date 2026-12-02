// expect: error out-of-bounds @ L15
// expect: error out-of-bounds @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_arith_operand_types.c
// Pins: 0065 item 2 (the error twin of ptr_arith_operand_types.c): the offset is the operand's value, exactly, whatever its type: an unsigned operand subtracted from a + 2 with u up to 3 forms a - 1, before the start of the array, and a plain char added with c up to 4 forms a + 4, more than one past the end of a three-element array: each is out-of-bounds at its pointer expression
// Pre-registered from record 0065 item 2 and the harness's invariant-2 check (audit round A finding 4, question 160), before any run on the next joined build
#include <cerastes.h>

int unsigned_before_start(unsigned u)
    CERASTES_REQUIRES(u <= 3U)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *e = a + 2;
  [[maybe_unused]] int *q = e - u;  // <- here
  return a[0];
}

int char_past_end(char c)
    CERASTES_REQUIRES(0 <= c && c <= 4)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  [[maybe_unused]] int *e = c + a;  // <- here
  return a[0];
}
