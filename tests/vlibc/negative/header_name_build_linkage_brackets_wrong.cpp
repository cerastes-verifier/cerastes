// expect: error postcondition @ L16
// mode: c++20; platform: linux
// twin: tests/vlibc/header_name_build_linkage_brackets.cpp
// Pins: the twin of header_name_build_linkage_brackets: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include </usr/include/stdlib.h>
extern "C++" {
#include <stdlib.h>
}
#include <cerastes.h>

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == x + 1)
{
  return abs(x);  // <- fails
}

int main()
{
  return 0;
}
