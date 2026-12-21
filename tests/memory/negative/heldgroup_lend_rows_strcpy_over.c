// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/heldgroup_lend_rows_strcpy.c
// Pins: Audit A2's rows_over: copying 8 bytes into a 4-byte row: one permission error at the call (the range does not cover the string)
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: permission at the marked line, no internal check
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void rows_over(char (*m)[4], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m[0], "abcdefg");  // <- here
}

int main(void)
{
  return 0;
}
