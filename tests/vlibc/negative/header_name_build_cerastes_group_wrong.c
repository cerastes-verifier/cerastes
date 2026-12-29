// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/vlibc/header_name_build_cerastes_group.c
// Pins: the twin of header_name_build_cerastes_group: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <stdlib.h>
#include "../headers/header_name_build_annot.h"

int h(int x)
    CERASTES_REQUIRES(0 <= x && x < 10)
    CERASTES_ENSURES(r, r == x + 1)
{
  return x;  // <- fails
}

int main(void)
{
  return 0;
}
