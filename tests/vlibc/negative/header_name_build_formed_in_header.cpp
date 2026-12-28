// expect: rejected cerastes-verifier_header_name @ tests/vlibc/headers/header_name_build_early.h:L2
// mode: c++20
// twin: tests/vlibc/header_name_build_guarded_headers.c
// Pins: record 0083 item 10 (5), Names: a header of the program pastes `vlibc_abs` before `<vlibc/stdlib.h>`, and two later parameters of the pieces' names excused the reads by their place.  Native binary (clang++-21, g++-16 and g++): `arm()` returns 7; the claim is 1.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <stdlib.h>
#include "../headers/header_name_build_early.h"
#include <vlibc/stdlib.h>

int other(int vlibc_, int abs)
{
  return vlibc_ < abs ? 1 : 0;
}

int main()
{
  return arm();
}
