// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/vlibc/header_name_build_pragma_line.c
// Pins: the twin of header_name_build_pragma_line: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
int helper(int x);
#pragma GCC diagnostic push
#pragma GCC diagnostic pop
#include <cerastes.h>
#include <stdlib.h>

int f(int x)
    CERASTES_REQUIRES(x == -1)
    CERASTES_ENSURES(r, r == 2)
{
  return abs(x);  // <- fails
}
