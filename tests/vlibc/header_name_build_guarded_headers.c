// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0083 item 10, question 2156: an ordinary program of guarded headers (one brings <stdlib.h>, one <cerastes.h>) is the same program for another compiler and is accepted.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include "headers/header_name_build_geom.h"
#include "headers/header_name_build_check.h"

int twice(int x)
{
  return 2 * x;
}

int g(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == 2 * x)
{
  return twice(x);  // <- fails
}

int main(void)
{
  return 0;
}
