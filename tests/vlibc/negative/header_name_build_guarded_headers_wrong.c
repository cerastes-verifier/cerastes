// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// Pins: the twin of header_name_build_guarded_headers: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include "../headers/header_name_build_geom.h"
#include "../headers/header_name_build_check.h"

int twice(int x)
{
  return 2 * x;
}

int g(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == 2 * x + 1)
{
  return twice(x);  // <- fails
}

int main(void)
{
  return 0;
}
